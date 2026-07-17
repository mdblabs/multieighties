/*
 * games/roamdemo/main.c — scroll vertical y bidireccional (MSX1).
 *
 * Un mapa cenital grande (48x40 tiles) con una cámara que recorre un circuito:
 * abajo, derecha, arriba, izquierda y en diagonal, demostrando scroll libre en
 * los dos ejes. Reutiliza map_draw(camx,camy) del módulo tilemap (que ya
 * soporta ambos ejes con envolvente).
 */
#include <stdint.h>
#include "msx/vdp.h"
#include "msx/tilemap.h"

#define T_GRASS 8    /* grupo 1 */
#define T_WATER 16   /* grupo 2 */
#define T_PATH  24   /* grupo 3 */
#define T_TREE  32   /* grupo 4 */
#define T_ROCK  40   /* grupo 5 */

static const uint8_t PAT_GRASS[8] = { 0x00, 0x00, 0x10, 0x00, 0x00, 0x02, 0x00, 0x40 };
static const uint8_t PAT_WATER[8] = { 0xCC, 0x66, 0x33, 0x99, 0xCC, 0x66, 0x33, 0x99 };
static const uint8_t PAT_PATH[8]  = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
static const uint8_t PAT_TREE[8]  = { 0x18, 0x3C, 0x7E, 0xFF, 0xFF, 0x7E, 0x3C, 0x18 };
static const uint8_t PAT_ROCK[8]  = { 0x00, 0x3C, 0x7E, 0x7E, 0x7E, 0x3C, 0x00, 0x00 };

#define MAPW 48
#define MAPH 40
static uint8_t map[MAPH * MAPW];

static uint8_t in_rect(uint8_t x, uint8_t y, uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1)
{
	return x >= x0 && x <= x1 && y >= y0 && y <= y1;
}

static void build_map(void)
{
	uint8_t x, y;
	for (y = 0; y < MAPH; y++) {
		for (x = 0; x < MAPW; x++) {
			uint8_t t = T_GRASS;
			if (in_rect(x, y, 6, 4, 13, 10) || in_rect(x, y, 30, 22, 41, 30))
				t = T_WATER;                       /* dos lagos */
			else if ((x % 12) == 0 || (y % 10) == 0)
				t = T_PATH;                         /* rejilla de caminos */
			else if (((x * 7 + y * 13) % 17) == 0)
				t = T_TREE;
			else if (((x * 5 + y * 11) % 29) == 0)
				t = T_ROCK;
			map[y * MAPW + x] = t;
		}
	}
}

void game_main(void)
{
	/* Circuito: {dx, dy, pasos}. */
	static const signed char tour[][3] = {
		{ 0,  1, 40 },   /* abajo   (vertical)     */
		{ 1,  0, 48 },   /* derecha (horizontal)   */
		{ 0, -1, 40 },   /* arriba                 */
		{ 1,  1, 40 },   /* diagonal abajo-derecha */
		{-1,  1, 40 },   /* diagonal abajo-izq.    */
		{-1, -1, 40 },   /* diagonal arriba-izq.   */
	};
	uint16_t camx = 0;
	uint8_t camy = 0;
	uint8_t seg = 0, step = 0;

	vdp_set_mode(VDP_GRAPHIC1);
	vdp_set_color(15, 2);
	vdp_set_pattern(T_GRASS, PAT_GRASS);
	vdp_set_pattern(T_WATER, PAT_WATER);
	vdp_set_pattern(T_PATH,  PAT_PATH);
	vdp_set_pattern(T_TREE,  PAT_TREE);
	vdp_set_pattern(T_ROCK,  PAT_ROCK);
	vdp_set_g1_color(1, 12, 2);   /* césped: verde oscuro sobre verde     */
	vdp_set_g1_color(2, 7, 4);    /* agua:   cian sobre azul              */
	vdp_set_g1_color(3, 10, 6);   /* camino: amarillo oscuro sobre marrón */
	vdp_set_g1_color(4, 12, 2);   /* árbol:  verde oscuro sobre verde     */
	vdp_set_g1_color(5, 14, 2);   /* roca:   gris sobre verde             */

	build_map();
	map_set(map, MAPW, MAPH);

	for (;;) {
		signed char dx = tour[seg][0];
		signed char dy = tour[seg][1];

		vdp_wait_vsync();
		map_draw(camx, camy);

		camx = (camx + dx + MAPW) % MAPW;
		camy = (camy + dy + MAPH) % MAPH;
		if (++step >= (uint8_t)tour[seg][2]) {
			step = 0;
			if (++seg >= 6)
				seg = 0;
		}
		vdp_wait_vsync();     /* controla la velocidad */
	}
}
