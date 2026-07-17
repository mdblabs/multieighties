/*
 * games/scenedemo/main.c — demo de escenarios conectados (grafo de pantallas).
 *
 * Tres pantallas comparten un tileset y se enlazan por salidas direccionales:
 *
 *              [HUB] --RIGHT--> [ESTE]
 *                |  ^
 *              DOWN |UP
 *                v  |
 *              [SUR]
 *
 * Sin entrada todavía (input/output es un módulo futuro), el demo recorre las
 * salidas por su cuenta para demostrar scene_load() y scene_exit(). Es también
 * el formato que genera el editor de escenarios: tileset + mapas + sprites +
 * structs scene_t enlazados por punteros (declaración forward y definición).
 */
#include <stdint.h>
#include "msx/vdp.h"
#include "msx/tileset.h"
#include "msx/tilemap.h"
#include "msx/scene.h"

/* -------- Tileset compartido (ver tiledemo para el detalle del modelo) ------ */
#define T_SKY 0   /* g0 */
#define T_STAR 1  /* g0 */
#define T_GROUND 8 /* g1 */
#define T_BRICK 16 /* g2 */

static const uint8_t PATTERNS[17 * 8] = {
	/* 0 SKY   */ 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	/* 1 STAR  */ 0x00,0x00,0x20,0x70,0x20,0x00,0x00,0x00,
	0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,
	/* 8 GROUND*/ 0x55,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
	0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,
	/* 16 BRICK*/ 0xFF,0x88,0x88,0xFF,0x22,0x22,0xFF,0x00,
};

static const uint8_t COLORS[32] = {
	VDP_COLOR(15, 4), VDP_COLOR(2, 12), VDP_COLOR(9, 6),
	0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,
	0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,
};

static const tileset_t TS = { 17, PATTERNS, COLORS };

/* -------- Mapas (se rellenan en runtime para no inflar el fuente) ----------- */
#define MW 32
#define MH 24
static uint8_t MAP_HUB[MH * MW];
static uint8_t MAP_ESTE[MH * MW];
static uint8_t MAP_SUR[MH * MW];

static void fill_map(uint8_t *m, uint8_t brick_col)
{
	uint8_t x, y;
	for (y = 0; y < MH; y++)
		for (x = 0; x < MW; x++) {
			uint8_t t = T_SKY;
			if (y >= 22)                    t = T_GROUND;
			else if (y >= 18 && x == brick_col) t = T_BRICK;
			else if (y < 16 && ((x * 5 + y * 7) % 19) == 0) t = T_STAR;
			m[y * MW + x] = t;
		}
}

/* -------- Sprites colocados en el HUB --------------------------------------- */
static const scene_sprite_t SPR_HUB[2] = {
	{  48, 120, 0, 11 },   /* patrón 0, amarillo claro */
	{ 180, 120, 0, 8  },   /* patrón 0, rojo medio     */
};

/* -------- Grafo de escenas: forward (extern) + definición ------------------- */
/* Las escenas se referencian entre sí, así que se declaran antes de definirse.
   El forward usa 'extern' (enlace externo) porque SDCC no admite la definición
   tentativa 'static const' como declaración adelantada. */
extern const scene_t SCENE_HUB;
extern const scene_t SCENE_ESTE;
extern const scene_t SCENE_SUR;

const scene_t SCENE_HUB = {
	&TS, MAP_HUB, MW, MH, SPR_HUB, 2, 0,
	/* up,        down,        left, right */
	{ 0, &SCENE_SUR, 0, &SCENE_ESTE }
};
const scene_t SCENE_ESTE = {
	&TS, MAP_ESTE, MW, MH, 0, 0, 0,
	{ 0, 0, &SCENE_HUB, 0 }
};
const scene_t SCENE_SUR = {
	&TS, MAP_SUR, MW, MH, 0, 0, 0,
	{ &SCENE_HUB, 0, 0, 0 }
};

/* Un cohete 16x16 como sprite del HUB (patrón 0). */
static const uint8_t SHIP[32] = {
	0x01,0x80, 0x01,0x80, 0x03,0xC0, 0x03,0xC0,
	0x07,0xE0, 0x07,0xE0, 0x0F,0xF0, 0x0F,0xF0,
	0x1F,0xF8, 0x1F,0xF8, 0x3F,0xFC, 0x3F,0xFC,
	0x7F,0xFE, 0x7F,0xFE, 0x66,0x66, 0xC6,0x63,
};

static void wait_frames(uint16_t n) { while (n--) vdp_wait_vsync(); }

void game_main(void)
{
	/* Recorrido automático de salidas para demostrar el grafo. */
	static const scene_dir_t tour[4] = { SCENE_RIGHT, SCENE_LEFT, SCENE_DOWN, SCENE_UP };
	const scene_t *cur = &SCENE_HUB;
	uint8_t i = 0;

	fill_map(MAP_HUB,  8);
	fill_map(MAP_ESTE, 16);
	fill_map(MAP_SUR,  24);

	vdp_set_mode(VDP_GRAPHIC1);
	vdp_set_color(15, 4);
	vdp_sprite_config(VDP_SPRITE_16, 0);
	vdp_sprite_pattern16(0, SHIP);

	for (;;) {
		const scene_t *nx;
		scene_load(cur);
		wait_frames(120);                 /* ~2 s por pantalla */

		nx = scene_exit(cur, tour[i]);
		if (nx) cur = nx;                 /* sigue la salida si existe */
		if (++i >= 4) i = 0;
	}
}
