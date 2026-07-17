/*
 * tilemap.c — mapa de tiles con cámara y scroll por software.
 *
 * map_draw() compone cada fila visible en un buffer y la vuelca a la tabla de
 * nombres con vdp_set_tiles() (una escritura secuencial por fila). Con la
 * pantalla de 32x24, redibujar la ventana completa cuesta 24 filas de 32 tiles.
 */
#include "msx/vdp.h"
#include "msx/tilemap.h"

#define VIEW_W 32   /* ancho de la ventana visible en tiles */
#define VIEW_H 24   /* alto de la ventana visible en tiles  */

static const uint8_t *s_tiles;
static uint16_t s_cols;
static uint8_t  s_rows;

void map_set(const uint8_t *tiles, uint16_t cols, uint8_t rows)
{
	s_tiles = tiles;
	s_cols = cols;
	s_rows = rows;
}

void map_draw(uint16_t camx, uint8_t camy)
{
	uint8_t rowbuf[VIEW_W];
	uint8_t sy, sx;

	for (sy = 0; sy < VIEW_H; sy++) {
		const uint8_t *maprow;
		uint16_t my = camy + sy;
		if (my >= s_rows)
			my -= s_rows;                 /* wrap vertical */
		maprow = s_tiles + my * s_cols;

		for (sx = 0; sx < VIEW_W; sx++) {
			uint16_t mx = camx + sx;
			if (mx >= s_cols)
				mx -= s_cols;         /* wrap horizontal */
			rowbuf[sx] = maprow[mx];
		}
		vdp_set_tiles(0, sy, rowbuf, VIEW_W);
	}
}
