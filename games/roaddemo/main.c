/*
 * games/roaddemo/main.c — efecto "horizonte que avanza" (coches / motos).
 *
 * Pseudo-3D sobre tiles: una carretera recta con PERSPECTIVA (estrecha en el
 * horizonte, ancha abajo). Los bordes (bandas rojas/blancas), el césped lateral
 * y la línea central alternan de color según la "distancia", y ese patrón se
 * desplaza hacia el jugador cada frame -> sensación de avanzar a toda velocidad.
 *
 * El cielo (parte superior) es fijo; solo se redibuja la zona de carretera.
 */
#include <stdint.h>
#include "msx/vdp.h"

/* Tiles sólidos, cada uno en su grupo de color de GRAPHIC1. */
#define T_SKY      0    /* grupo 0 */
#define T_GRASS_L  8    /* grupo 1 */
#define T_GRASS_D  16   /* grupo 2 */
#define T_ROAD     24   /* grupo 3 */
#define T_RUMBLE_R 32   /* grupo 4 */
#define T_RUMBLE_W 40   /* grupo 5 */
#define T_DASH     48   /* grupo 6 */

static const uint8_t PAT_BLANK[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
static const uint8_t PAT_SOLID[8] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };

#define HORIZON  8    /* primeras filas = cielo (fijas)          */
#define ROAD_H   16   /* filas de carretera (HORIZON .. 23)      */
#define CENTER   16   /* columna central (de 32)                 */

void game_main(void)
{
	uint8_t offset = 0;
	uint8_t r, col;
	uint8_t rowbuf[32];

	vdp_set_mode(VDP_GRAPHIC1);
	vdp_set_color(15, 5);                    /* borde azul claro (cielo) */

	vdp_set_pattern(T_SKY,      PAT_BLANK);
	vdp_set_pattern(T_GRASS_L,  PAT_SOLID);
	vdp_set_pattern(T_GRASS_D,  PAT_SOLID);
	vdp_set_pattern(T_ROAD,     PAT_SOLID);
	vdp_set_pattern(T_RUMBLE_R, PAT_SOLID);
	vdp_set_pattern(T_RUMBLE_W, PAT_SOLID);
	vdp_set_pattern(T_DASH,     PAT_SOLID);

	vdp_set_g1_color(0, 15, 5);   /* cielo:      azul claro           */
	vdp_set_g1_color(1, 3,  3);   /* césped claro: verde claro        */
	vdp_set_g1_color(2, 12, 12);  /* césped osc.:  verde oscuro       */
	vdp_set_g1_color(3, 14, 14);  /* asfalto:      gris               */
	vdp_set_g1_color(4, 8,  8);   /* banda roja                       */
	vdp_set_g1_color(5, 15, 15);  /* banda blanca                     */
	vdp_set_g1_color(6, 15, 15);  /* línea central blanca             */

	/* Cielo fijo (filas 0..HORIZON-1). */
	{
		uint8_t sky[32];
		for (col = 0; col < 32; col++)
			sky[col] = T_SKY;
		for (r = 0; r < HORIZON; r++)
			vdp_set_tiles(0, r, sky, 32);
	}

	for (;;) {
		vdp_wait_vsync();

		for (r = 0; r < ROAD_H; r++) {
			/* Perspectiva: semiancho de la carretera crece con la
			   profundidad (estrecha arriba, ancha abajo). */
			uint8_t hw = 2 + (uint8_t)((uint16_t)r * 12 / (ROAD_H - 1));
			/* Fase de las bandas; +offset las hace avanzar hacia abajo. */
			uint8_t band = ((r + offset) >> 1) & 1;
			uint8_t grass  = band ? T_GRASS_L : T_GRASS_D;
			uint8_t rumble = band ? T_RUMBLE_W : T_RUMBLE_R;
			uint8_t dash_on = ((r + offset) & 2) ? 1 : 0;

			for (col = 0; col < 32; col++) {
				uint8_t adist = (col >= CENTER) ? (col - CENTER) : (CENTER - col);
				uint8_t t;
				if (adist > hw)
					t = grass;                 /* fuera de la carretera */
				else if (adist == hw)
					t = rumble;                /* borde (banda) */
				else if (col == CENTER && dash_on)
					t = T_DASH;                /* línea central discontinua */
				else
					t = T_ROAD;                /* asfalto */
				rowbuf[col] = t;
			}
			vdp_set_tiles(0, HORIZON + r, rowbuf, 32);
		}

		offset++;              /* avanza el patrón -> ilusión de velocidad */
	}
}
