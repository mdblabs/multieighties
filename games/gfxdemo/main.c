/*
 * games/gfxdemo/main.c — demo de los cuatro modos gráficos del MSX1.
 *
 * Selecciona el modo en tiempo de compilación con -DDEMO_MODE=n (0..3):
 *   0 = TEXT1 (SCREEN 0)   1 = GRAPHIC1 (SCREEN 1)
 *   2 = GRAPHIC2 (SCREEN 2) 3 = MULTICOLOR (SCREEN 3)
 *
 * Es un demo específico de MSX: usa el API del VDP (msx/vdp.h) para mostrar
 * las capacidades propias de cada modo, más allá del núcleo portable.
 */
#include <stdint.h>
#include "msx/vdp.h"

#ifndef DEMO_MODE
#define DEMO_MODE 2
#endif

void game_main(void)
{
#if DEMO_MODE == 0
	/* ---- SCREEN 0: texto de 40 columnas, un color ---- */
	vdp_set_mode(VDP_TEXT1);
	vdp_set_color(15, 4);                       /* blanco sobre azul */
	vdp_print(4, 2,  "MULTIEIGHTIES - MODO 0 / TEXT1");
	vdp_print(4, 4,  "40 COLUMNAS x 24 FILAS, MONOCOLOR");
	vdp_print(0, 7,  "0123456789012345678901234567890123456789");
	vdp_print(4, 10, "ABCDEFGHIJKLMNOPQRSTUVWXYZ 0123456789");
	vdp_print(4, 12, "el zorro marron salta sobre el perro");

#elif DEMO_MODE == 1
	/* ---- SCREEN 1: texto de 32 col con color por grupo de códigos ---- */
	{
		uint8_t g, i, col, row;
		vdp_set_mode(VDP_GRAPHIC1);
		vdp_set_color(15, 1);
		/* Colorea cada uno de los 32 grupos con un color distinto. */
		for (g = 0; g < 32; g++)
			vdp_set_g1_color(g, (g & 0x0F) ? (g & 0x0F) : 15, 1);
		vdp_print(3, 0, "MODO 1 / GRAPHIC1");
		/* Rejilla con los 256 caracteres (color segun su codigo). */
		for (i = 0;; i++) {
			col = i & 31;
			row = 3 + (i >> 5);
			vdp_putchar(col, row, i);
			if (i == 255)
				break;
		}
	}

#elif DEMO_MODE == 2
	/* ---- SCREEN 2: bitmap de 256x192 ---- */
	{
		uint16_t x;
		uint8_t y, c;
		vdp_set_mode(VDP_GRAPHIC2);

		/* Marco blanco. */
		for (x = 0; x < 256; x++) {
			vdp_plot(x, 0, 15);
			vdp_plot(x, 191, 15);
		}
		for (y = 0; y < 192; y++) {
			vdp_plot(0, y, 15);
			vdp_plot(255, y, 15);
		}
		/* Aspa (dos diagonales) en distintos colores. */
		for (y = 0; y < 192; y++) {
			x = (uint16_t)y * 256 / 192;
			vdp_plot(x, y, 10);
			vdp_plot(255 - x, y, 7);
		}
		/* Barras de color horizontales (una por color de paleta). */
		for (c = 2; c < 16; c++) {
			y = 8 + (c - 2) * 12;
			for (x = 40; x < 216; x++)
				vdp_plot(x, y, c);
		}
	}

#elif DEMO_MODE == 3
	/* ---- SCREEN 3: 64x48 bloques de 16 colores ---- */
	{
		uint8_t bx, by;
		vdp_set_mode(VDP_MULTICOLOR);
		vdp_set_color(0, 1);
		for (by = 0; by < 48; by++)
			for (bx = 0; bx < 64; bx++)
				vdp_mc_plot(bx, by, ((bx >> 2) + (by >> 2)) & 15);
	}

#else
#error "DEMO_MODE debe ser 0, 1, 2 o 3"
#endif
}
