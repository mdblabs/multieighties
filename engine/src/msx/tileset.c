/*
 * tileset.c — carga de un juego de tiles en GRAPHIC1.
 *
 * Se apoya en las primitivas de carga masiva del VDP: los patrones van en una
 * escritura secuencial (vdp_set_patterns) y los 32 colores de grupo en otra
 * (vdp_set_g1_colors). Ver msx/tileset.h para el modelo de color de SCREEN 1.
 */
#include "msx/vdp.h"
#include "msx/tileset.h"

void tileset_load(const tileset_t *ts)
{
	vdp_set_patterns(0, ts->patterns, ts->count);
	vdp_set_g1_colors(ts->colors);
}
