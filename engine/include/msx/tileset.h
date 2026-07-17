/*
 * msx/tileset.h — juego de tiles (patrones + color) para GRAPHIC1.
 *
 * Un "tileset" agrupa los patrones de 8x8 de un mapa y el color de cada grupo,
 * de modo que un juego los cargue con una sola llamada (tileset_load) en vez de
 * repetir vdp_set_pattern()/vdp_set_g1_color() tile a tile. Es el formato que
 * genera el editor de tiles de la herramienta web.
 *
 * MODELO DE COLOR DE SCREEN 1 (importante):
 *   En GRAPHIC1 el color NO va por tile sino por GRUPO de 8 códigos: los tiles
 *   0-7 comparten un par (tinta, fondo), los 8-15 otro, ... hasta 32 grupos.
 *   Por eso 'colors' tiene 32 entradas (una por grupo), con el byte empaquetado
 *   como (fg << 4) | bg. Para dar a un tile su propio color, colócalo en un
 *   código múltiplo de 8 (inicio de grupo), igual que en los demos.
 *
 * El mapa (qué tile va en cada celda) es independiente y lo gestiona tilemap.h
 * con map_set()/map_draw(); un tileset solo describe el aspecto de los tiles.
 */
#ifndef MULTIEIGHTIES_MSX_TILESET_H
#define MULTIEIGHTIES_MSX_TILESET_H

#include <stdint.h>

typedef struct {
	uint8_t        count;      /* nº de patrones (1..255), códigos 0..count-1 */
	const uint8_t *patterns;   /* count*8 bytes: 8 por tile (bit7 = izquierda) */
	const uint8_t *colors;     /* 32 bytes: (fg<<4)|bg, uno por grupo de 8 tiles */
} tileset_t;

/*
 * Carga el tileset en la VRAM del modo actual (debe ser GRAPHIC1): vuelca los
 * 'count' patrones a la tabla de patrones desde el código 0 y los 32 colores de
 * grupo a la tabla de color. No toca la tabla de nombres (el mapa).
 */
void tileset_load(const tileset_t *ts);

#endif /* MULTIEIGHTIES_MSX_TILESET_H */
