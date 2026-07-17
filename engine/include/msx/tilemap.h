/*
 * msx/tilemap.h — mapa de tiles con cámara (scroll por software).
 *
 * El TMS9918 del MSX1 NO tiene scroll por hardware, así que el scroll se hace
 * redibujando la ventana visible (32x24 tiles) de un mapa mayor cuando la
 * cámara se mueve. El paso mínimo es de 1 tile (8 px): scroll "grueso", como
 * en los juegos de la época.
 *
 * El mapa es un array de bytes row-major; cada byte es el número de patrón
 * (tile) de esa celda. Debe estar cargado el tileset con vdp_set_pattern() y
 * un modo de tiles (TEXT1 o GRAPHIC1) con vdp_set_mode().
 */
#ifndef MULTIEIGHTIES_MSX_TILEMAP_H
#define MULTIEIGHTIES_MSX_TILEMAP_H

#include <stdint.h>

/* Fija el mapa actual: cols*rows bytes, row-major. (cols*rows <= 65535). */
void map_set(const uint8_t *tiles, uint16_t cols, uint8_t rows);

/*
 * Redibuja la ventana visible con la esquina superior izquierda de la cámara
 * en (camx, camy), en coordenadas de TILE. Envuelve (wrap) en ambos ejes, lo
 * que permite mapas cíclicos sin fin.
 */
void map_draw(uint16_t camx, uint8_t camy);

#endif /* MULTIEIGHTIES_MSX_TILEMAP_H */
