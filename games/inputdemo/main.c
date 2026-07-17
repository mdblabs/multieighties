/*
 * games/inputdemo/main.c — demo del módulo de input (joystick + teclado).
 *
 * Mueves un personaje con la cruceta del joystick o las flechas del teclado por
 * una pantalla; al salir por el borde izquierdo/derecho se sigue la SALIDA de la
 * escena (scene_exit) y se entra en la vecina, reapareciendo por el lado opuesto.
 * El disparo / ESPACIO cambia el color del personaje (detección de flanco).
 *
 * Junta todo el motor: input + escenas enlazadas + tileset/mapa + sprites.
 */
#include <stdint.h>
#include "msx/vdp.h"
#include "msx/tileset.h"
#include "msx/tilemap.h"
#include "msx/scene.h"
#include "msx/input.h"

/* ---- Tileset (cielo 0, estrella 1, suelo 8, ladrillo 16) ------------------- */
static const uint8_t PATTERNS[17 * 8] = {
	/* 0 */ 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	/* 1 */ 0x00,0x00,0x20,0x70,0x20,0x00,0x00,0x00,
	0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,
	/* 8 */ 0x55,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
	0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,
	/* 16 */ 0xFF,0x88,0x88,0xFF,0x22,0x22,0xFF,0x00,
};
static const uint8_t COLORS[32] = {
	VDP_COLOR(15,4), VDP_COLOR(2,12), VDP_COLOR(9,6),
	0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,
	0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,
};
static const tileset_t TS = { 17, PATTERNS, COLORS };

#define MW 32
#define MH 24
static uint8_t MAP_L[MH * MW];
static uint8_t MAP_R[MH * MW];

static void fill_map(uint8_t *m, uint8_t brick_col)
{
	uint8_t x, y;
	for (y = 0; y < MH; y++)
		for (x = 0; x < MW; x++) {
			uint8_t t = 0;                                  /* cielo */
			if (y >= 22)                       t = 8;       /* suelo */
			else if (y >= 17 && x == brick_col) t = 16;     /* columna */
			else if (y < 15 && ((x * 5 + y * 7) % 17) == 0) t = 1; /* estrellas */
			m[y * MW + x] = t;
		}
}

/* ---- Grafo: dos pantallas conectadas izquierda/derecha -------------------- */
extern const scene_t SCENE_L;
extern const scene_t SCENE_R;
const scene_t SCENE_L = { &TS, MAP_L, MW, MH, 0, 0, 0, { 0, 0, 0, &SCENE_R } };
const scene_t SCENE_R = { &TS, MAP_R, MW, MH, 0, 0, 0, { 0, 0, &SCENE_L, 0 } };

/* Personaje 16x16 (una "pelota"). */
static const uint8_t PLAYER[32] = {
	0x07,0xE0, 0x1F,0xF8, 0x3F,0xFC, 0x7F,0xFE,
	0x7F,0xFE, 0xFF,0xFF, 0xFF,0xFF, 0xFF,0xFF,
	0xFF,0xFF, 0xFF,0xFF, 0xFF,0xFF, 0x7F,0xFE,
	0x7F,0xFE, 0x3F,0xFC, 0x1F,0xF8, 0x07,0xE0,
};

void game_main(void)
{
	static const uint8_t COLS[4] = { 11, 7, 2, 9 };   /* colores del personaje */
	const scene_t *cur = &SCENE_L;
	int16_t px = 120, py = 96;
	uint8_t col = 0;

	fill_map(MAP_L, 8);
	fill_map(MAP_R, 24);

	vdp_set_mode(VDP_GRAPHIC1);
	vdp_set_color(15, 4);
	vdp_sprite_config(VDP_SPRITE_16, 0);
	vdp_sprite_pattern16(0, PLAYER);
	scene_load(cur);

	for (;;) {
		uint8_t s;

		input_poll();
		s = input_state();

		if (s & BTN_LEFT)  px -= 2;
		if (s & BTN_RIGHT) px += 2;
		if (s & BTN_UP)    py -= 2;
		if (s & BTN_DOWN)  py += 2;
		if (py < 0)   py = 0;
		if (py > 160) py = 160;

		/* Disparo / ESPACIO: siguiente color (solo en el flanco de pulsación). */
		if (input_pressed() & BTN_A)
			col = (uint8_t)((col + 1) & 3);

		/* Bordes: seguir la salida direccional si existe. */
		if (px < 0) {
			const scene_t *n = scene_exit(cur, SCENE_LEFT);
			if (n) { cur = n; scene_load(cur); px = 232; } else px = 0;
		} else if (px > 240) {
			const scene_t *n = scene_exit(cur, SCENE_RIGHT);
			if (n) { cur = n; scene_load(cur); px = 8; } else px = 240;
		}

		vdp_wait_vsync();
		vdp_sprite(0, (uint8_t)px, (uint8_t)py, 0, COLS[col]);
	}
}
