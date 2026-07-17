/*
 * games/scrolldemo/main.c — scroll horizontal por software (MSX1).
 *
 * Un paisaje cíclico (cielo con estrellas, suelo y columnas de ladrillo) que
 * se desplaza en horizontal. Como el TMS9918 no tiene scroll por hardware, el
 * movimiento avanza de tile en tile (8 px) redibujando la ventana visible.
 */
#include <stdint.h>
#include "msx/vdp.h"
#include "msx/tilemap.h"

/* Tiles (números de patrón). Cada uno en un grupo de color distinto de
   GRAPHIC1 (el color va por grupos de 8 códigos consecutivos). */
#define T_SKY    0    /* grupo 0 */
#define T_STAR   1    /* grupo 0 */
#define T_GROUND 8    /* grupo 1 */
#define T_BRICK  16   /* grupo 2 */

static const uint8_t PAT_SKY[8]    = { 0, 0, 0, 0, 0, 0, 0, 0 };
static const uint8_t PAT_STAR[8]   = { 0x00, 0x00, 0x20, 0x70, 0x20, 0x00, 0x00, 0x00 };
static const uint8_t PAT_GROUND[8] = { 0x55, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
static const uint8_t PAT_BRICK[8]  = { 0xFF, 0x88, 0x88, 0xFF, 0x22, 0x22, 0xFF, 0x00 };

#define MAPW 64
#define MAPH 24
static uint8_t map[MAPH * MAPW];

static void build_map(void)
{
	uint16_t c;
	uint8_t r;
	for (c = 0; c < MAPW; c++) {
		for (r = 0; r < MAPH; r++) {
			uint8_t t = T_SKY;
			if (r >= 22)
				t = T_GROUND;                       /* suelo (2 filas) */
			else if (r >= 19 && (c % 13) < 2)
				t = T_BRICK;                        /* columnas de 3 de alto */
			else if (r < 17 && ((c * 7 + r * 11) % 23) == 0)
				t = T_STAR;                         /* estrellas dispersas */
			map[r * MAPW + c] = t;
		}
	}
}

void game_main(void)
{
	uint16_t camx = 0;

	vdp_set_mode(VDP_GRAPHIC1);
	vdp_set_color(15, 5);                 /* borde azul claro (como el cielo) */

	vdp_set_pattern(T_SKY,    PAT_SKY);
	vdp_set_pattern(T_STAR,   PAT_STAR);
	vdp_set_pattern(T_GROUND, PAT_GROUND);
	vdp_set_pattern(T_BRICK,  PAT_BRICK);

	vdp_set_g1_color(0, 15, 5);           /* cielo/estrellas: blanco s/ azul claro */
	vdp_set_g1_color(1, 2, 12);           /* suelo: verde              */
	vdp_set_g1_color(2, 9, 6);            /* ladrillo: rojo claro s/ rojo oscuro */

	build_map();
	map_set(map, MAPW, MAPH);

	for (;;) {
		vdp_wait_vsync();
		map_draw(camx, 0);
		if (++camx >= MAPW)
			camx = 0;                 /* mapa cíclico */
		vdp_wait_vsync();             /* controla la velocidad de scroll */
	}
}
