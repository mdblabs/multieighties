/*
 * games/tiledemo/main.c — demo del módulo tileset (GRAPHIC1).
 *
 * Muestra el flujo completo de tiles: un tileset_t (patrones + colores de
 * grupo) cargado de una sola llamada con tileset_load(), y un mapa dibujado
 * con map_set()/map_draw(). Este es el formato que genera el editor de tiles
 * de la herramienta web: dos arrays (PATTERNS, COLORS) y un array de mapa.
 *
 * Recordatorio del color en SCREEN 1: va por GRUPO de 8 códigos, así que cada
 * tile con color propio se coloca al inicio de un grupo (0, 8, 16, ...).
 */
#include <stdint.h>
#include "msx/vdp.h"
#include "msx/tileset.h"
#include "msx/tilemap.h"

/* Códigos de tile, uno por grupo para tener color independiente. */
#define T_SKY    0    /* grupo 0 */
#define T_STAR   1    /* grupo 0 (comparte color con el cielo) */
#define T_GROUND 8    /* grupo 1 */
#define T_BRICK  16   /* grupo 2 */

/* Patrones: 17 tiles (códigos 0..16). Los huecos entre grupos van a cero. */
static const uint8_t PATTERNS[17 * 8] = {
	/* 0  SKY    */ 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	/* 1  STAR   */ 0x00,0x00,0x20,0x70,0x20,0x00,0x00,0x00,
	/* 2..7 libres */
	0,0,0,0,0,0,0,0,  0,0,0,0,0,0,0,0,  0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,  0,0,0,0,0,0,0,0,  0,0,0,0,0,0,0,0,
	/* 8  GROUND */ 0x55,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
	/* 9..15 libres */
	0,0,0,0,0,0,0,0,  0,0,0,0,0,0,0,0,  0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,  0,0,0,0,0,0,0,0,  0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,
	/* 16 BRICK  */ 0xFF,0x88,0x88,0xFF,0x22,0x22,0xFF,0x00,
};

/* Color por grupo (fg<<4)|bg. Solo importan los grupos usados; resto por defecto. */
static const uint8_t COLORS[32] = {
	/* g0 cielo   */ VDP_COLOR(15, 4),   /* blanco s/ azul osc.   */
	/* g1 suelo   */ VDP_COLOR(2, 12),   /* verde  s/ verde osc.  */
	/* g2 ladrillo*/ VDP_COLOR(9, 6),    /* rojo cl. s/ rojo osc. */
	/* g3..g31    */
	0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,
	0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,0xF1,
};

static const tileset_t TS = { 17, PATTERNS, COLORS };

#define MAPW 32
#define MAPH 24
static uint8_t map[MAPH * MAPW];

static void build_map(void)
{
	uint8_t x, y;
	for (y = 0; y < MAPH; y++) {
		for (x = 0; x < MAPW; x++) {
			uint8_t t = T_SKY;
			if (y >= 22)
				t = T_GROUND;                           /* suelo (2 filas) */
			else if (y >= 19 && (x % 7) == 0)
				t = T_BRICK;                            /* columnas */
			else if (y < 17 && ((x * 7 + y * 11) % 23) == 0)
				t = T_STAR;                             /* estrellas */
			map[y * MAPW + x] = t;
		}
	}
}

void game_main(void)
{
	vdp_set_mode(VDP_GRAPHIC1);
	vdp_set_color(15, 4);           /* borde azul oscuro, como el cielo */

	tileset_load(&TS);              /* patrones + colores en una llamada */

	build_map();
	map_set(map, MAPW, MAPH);
	map_draw(0, 0);                 /* dibuja la pantalla una vez */

	for (;;)
		vdp_wait_vsync();           /* escena estática */
}
