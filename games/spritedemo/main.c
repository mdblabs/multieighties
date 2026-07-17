/*
 * games/spritedemo/main.c — demo de sprites del TMS9918 (MSX1).
 *
 * Fondo en GRAPHIC1 (texto) con sprites 16x16 superpuestos: una fila de
 * "pelotas" estáticas de distintos colores y una "nave" que se desplaza
 * horizontalmente, actualizada una vez por frame (vdp_wait_vsync).
 */
#include <stdint.h>
#include "msx/vdp.h"

/* Patrón 16x16 de una nave/cohete apuntando hacia arriba (16 filas [izq,der]). */
static const uint8_t SHIP[32] = {
	0x01,0x80, 0x01,0x80, 0x03,0xC0, 0x03,0xC0,
	0x07,0xE0, 0x07,0xE0, 0x0F,0xF0, 0x0F,0xF0,
	0x1F,0xF8, 0x1F,0xF8, 0x3F,0xFC, 0x3F,0xFC,
	0x7F,0xFE, 0x7F,0xFE, 0x66,0x66, 0xC6,0x63,
};

/* Patrón 16x16 de una pelota (círculo relleno). */
static const uint8_t BALL[32] = {
	0x07,0xE0, 0x1F,0xF8, 0x3F,0xFC, 0x7F,0xFE,
	0x7F,0xFE, 0xFF,0xFF, 0xFF,0xFF, 0xFF,0xFF,
	0xFF,0xFF, 0xFF,0xFF, 0xFF,0xFF, 0x7F,0xFE,
	0x7F,0xFE, 0x3F,0xFC, 0x1F,0xF8, 0x07,0xE0,
};

#define PAT_SHIP  0   /* nº de patrón (múltiplo de 4 para sprites 16x16) */
#define PAT_BALL  4

void game_main(void)
{
	static const uint8_t ball_colors[6] = { 2, 8, 10, 11, 7, 13 };
	uint8_t i;
	uint8_t x = 0;

	vdp_set_mode(VDP_GRAPHIC1);
	vdp_set_color(15, 1);                 /* texto blanco sobre negro */
	vdp_print(3, 0, "MULTIEIGHTIES - SPRITES");
	vdp_print(1, 2, "16x16, un color, 4 por linea");

	vdp_sprite_config(VDP_SPRITE_16, 0);  /* todos los sprites a 16x16 */
	vdp_sprite_pattern16(PAT_SHIP, SHIP);
	vdp_sprite_pattern16(PAT_BALL, BALL);
	vdp_sprites_clear();

	/* Seis pelotas estáticas, repartidas para no juntar >4 en una línea. */
	for (i = 0; i < 6; i++)
		vdp_sprite((uint8_t)(i + 1),
		           (uint8_t)(24 + i * 34),
		           (uint8_t)(56 + (i & 1) * 40),
		           PAT_BALL, ball_colors[i]);

	/* Nave (sprite 0) desplazándose, un píxel por frame. */
	for (;;) {
		vdp_wait_vsync();
		vdp_sprite(0, x, 150, PAT_SHIP, 11);
		x++;                              /* uint8_t: da la vuelta en 255->0 */
	}
}
