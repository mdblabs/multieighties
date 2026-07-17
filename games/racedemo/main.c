/*
 * games/racedemo/main.c — demo del motor de carretera pseudo-3D (road.h).
 *
 * Recorre una pista con rectas, curvas a izquierda/derecha y colinas, con un
 * coche (sprite) fijo en la parte inferior. Cada ~10 s alterna entre dos
 * configuraciones (pradera y desierto) para mostrar que el motor es configurable.
 */
#include <stdint.h>
#include "msx/vdp.h"
#include "msx/road.h"

/* Pista cíclica: {longitud, curva, colina}. Suma de longitudes <= 255. */
static const road_seg_t TRACK[] = {
	{ 30,  0,  0 },   /* recta                       */
	{ 20,  3,  0 },   /* curva derecha               */
	{ 16,  0,  3 },   /* subida                      */
	{ 22, -4,  0 },   /* curva izquierda             */
	{ 16,  0, -3 },   /* bajada                      */
	{ 18,  6,  2 },   /* curva derecha fuerte + sube */
	{ 24,  0,  0 },   /* recta                       */
	{ 20, -6, -2 },   /* curva izq. fuerte + baja    */
};

/* Dos configuraciones para demostrar que todo es ajustable. */
static const road_config_t CFG_GRASS = {
	9,          /* horizon    */
	13, 1,      /* near_hw, far_hw */
	80, 5,      /* curve_gain, hill_gain */
	1, 1,       /* stripe, lanes */
	5, 3, 12, 14, 8, 15, 15   /* sky, grass1/2, road, rumble1/2, line */
};
static const road_config_t CFG_DESERT = {
	8,
	14, 1,
	96, 6,
	2, 2,
	7, 11, 10, 14, 6, 15, 15
};

/* Coche 16x16 (vista trasera). */
static const uint8_t CAR[32] = {
	0x00,0x00, 0x0F,0xF0, 0x0F,0xF0, 0x3F,0xFC,
	0x3F,0xFC, 0x7F,0xFE, 0x7F,0xFE, 0xFF,0xFF,
	0xFF,0xFF, 0xE7,0xE7, 0xE7,0xE7, 0xFF,0xFF,
	0x7F,0xFE, 0x7E,0x7E, 0x00,0x00, 0x00,0x00,
};

static void setup_car(void)
{
	vdp_sprite_config(VDP_SPRITE_16, 0);
	vdp_sprite_pattern16(0, CAR);
	vdp_sprite(0, 120, 162, 0, 8);   /* rojo, centrado abajo */
}

void game_main(void)
{
	uint16_t pos = 0;
	uint16_t timer = 0;
	uint8_t which = 0;

	road_init(&CFG_GRASS);
	road_track(TRACK, sizeof(TRACK) / sizeof(TRACK[0]));
	setup_car();

	for (;;) {
		vdp_wait_vsync();
		road_render(pos, 0);
		pos++;                       /* velocidad de avance */

		if (++timer >= 600) {        /* ~10 s: alterna configuración */
			timer = 0;
			which ^= 1;
			road_init(which ? &CFG_DESERT : &CFG_GRASS);
			setup_car();             /* road_init reinicia el modo/sprites */
		}
	}
}
