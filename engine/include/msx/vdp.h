/*
 * msx/vdp.h — API del VDP TMS9918 (MSX1), acceso directo por puertos.
 *
 * Cubre los cuatro modos gráficos del MSX1:
 *
 *   VDP_TEXT1       SCREEN 0   40x24 texto, un color (R7), sin sprites
 *   VDP_GRAPHIC1    SCREEN 1   32x24 texto, color por grupo de 8 códigos
 *   VDP_GRAPHIC2    SCREEN 2   256x192 bitmap (fg/bg por fila de 8 px)
 *   VDP_MULTICOLOR  SCREEN 3   64x48 bloques de color de 16 colores
 *
 * Este módulo es específico de MSX. El núcleo portable del motor está en
 * engine.h; aquí exponemos las capacidades propias del hardware de vídeo.
 *
 * Paleta MSX (índices para los parámetros 'color'/'fg'/'bg'):
 *   0 transparente   4 azul osc.   8 rojo med.   12 verde osc.
 *   1 negro          5 azul cl.    9 rojo cl.    13 magenta
 *   2 verde med.     6 rojo osc.  10 amar. osc.  14 gris
 *   3 verde cl.      7 cian       11 amar. cl.   15 blanco
 */
#ifndef MULTIEIGHTIES_MSX_VDP_H
#define MULTIEIGHTIES_MSX_VDP_H

#include <stdint.h>

/*
 * Empaqueta un par (tinta, fondo) en el byte de color del VDP: (fg<<4)|bg.
 * El cast a uint8_t evita el aviso de SDCC al plegar la constante y deja claro
 * el tipo. Útil para construir tablas de color (p.ej. el 'colors' de tileset_t).
 */
#define VDP_COLOR(fg, bg) ((uint8_t)(((fg) << 4) | ((bg) & 0x0F)))

typedef enum {
	VDP_TEXT1      = 0,   /* SCREEN 0 */
	VDP_GRAPHIC1   = 1,   /* SCREEN 1 */
	VDP_GRAPHIC2   = 2,   /* SCREEN 2 */
	VDP_MULTICOLOR = 3    /* SCREEN 3 */
} vdp_mode_t;

/*
 * Selecciona un modo: programa los registros R0-R7 del VDP e inicializa las
 * tablas en VRAM (nombre, patrones, color, sprites) con una disposición
 * estándar, dejando la pantalla lista y en blanco. Deshabilita interrupciones
 * (el motor gestiona el VDP directamente, no usa la interrupción de la BIOS).
 */
void vdp_set_mode(vdp_mode_t mode);

/* Color de texto/borde global (registro R7). En modos gráficos fija el borde. */
void vdp_set_color(uint8_t fg, uint8_t bg);

/*
 * GRAPHIC1: color de un grupo. El color en SCREEN 1 va por CÓDIGO de carácter,
 * no por posición: cada grupo cubre 8 códigos consecutivos (group 0 = códigos
 * 0-7, group 1 = 8-15, ... group 31 = 248-255).
 */
void vdp_set_g1_color(uint8_t group, uint8_t fg, uint8_t bg);

/*
 * GRAPHIC1: fija de una vez el color de los 32 grupos. 'colors32' apunta a 32
 * bytes, uno por grupo, con el formato (fg << 4) | bg. Equivale a 32 llamadas
 * a vdp_set_g1_color pero con una sola escritura secuencial a VRAM.
 */
void vdp_set_g1_colors(const uint8_t *colors32);

/* TEXT1 / GRAPHIC1: escribe un carácter / cadena en la celda (col,row). */
void vdp_putchar(uint8_t col, uint8_t row, uint8_t ch);
void vdp_print(uint8_t col, uint8_t row, const char *s);

/* Define el patrón (8 bytes) de un tile en la tabla de patrones del modo actual. */
void vdp_set_pattern(uint8_t tile, const uint8_t *data8);

/*
 * Define 'count' patrones consecutivos a partir del código 'first' en una sola
 * escritura secuencial (count*8 bytes en 'data'). Útil para cargar un tileset
 * completo de golpe. El rango first..first+count-1 debe caber en la tabla.
 */
void vdp_set_patterns(uint8_t first, const uint8_t *data, uint16_t count);

/* Escribe 'n' números de tile en la tabla de nombres a partir de (col,row). */
void vdp_set_tiles(uint8_t col, uint8_t row, const uint8_t *tiles, uint8_t n);

/*
 * GRAPHIC2: enciende el píxel (x,y) con 'color'. Limitación del hardware:
 * los 8 píxeles horizontales de una misma fila comparten un color de tinta
 * y uno de fondo, así que el último color usado en ese grupo prevalece.
 * x: 0-255, y: 0-191.
 */
void vdp_plot(uint16_t x, uint8_t y, uint8_t color);

/* MULTICOLOR: pinta el bloque (bx,by) con 'color' (0-15). bx: 0-63, by: 0-47. */
void vdp_mc_plot(uint8_t bx, uint8_t by, uint8_t color);

/* -------------------------------------------------------------------------- */
/* Sprites (TMS9918)                                                          */
/* -------------------------------------------------------------------------- */
/*
 * 32 sprites, disponibles en GRAPHIC1, GRAPHIC2 y MULTICOLOR (no en TEXT1).
 * Cada sprite es de un solo color (1-15; 0 = transparente). Límite de hardware:
 * como máximo 4 sprites por línea de barrido (el 5º y siguientes no se dibujan).
 */

typedef enum {
	VDP_SPRITE_8  = 0,   /* 8x8   */
	VDP_SPRITE_16 = 1    /* 16x16 */
} vdp_sprite_size_t;

/*
 * Fija el tamaño de TODOS los sprites y la magnificación (x2). Afecta al
 * registro R1, preservando los bits de modo. Llamar tras vdp_set_mode().
 */
void vdp_sprite_config(vdp_sprite_size_t size, uint8_t magnify);

/*
 * Define un patrón de sprite.
 *   _8:  'data' = 8 filas de 1 byte  (bit7 = píxel izquierdo).
 *   _16: 'data' = 16 filas de 2 bytes [izq, der] en orden natural de lectura;
 *        internamente se reordena al formato de 4 cuadrantes del VDP.
 * 'num' es el número de patrón que se guardará en el atributo del sprite.
 * Para 16x16 debe ser múltiplo de 4 (cada patrón ocupa 4 slots de 8x8).
 */
void vdp_sprite_pattern8(uint8_t num, const uint8_t *data);
void vdp_sprite_pattern16(uint8_t num, const uint8_t *data);

/*
 * Coloca/actualiza el sprite 'id' (0-31). (x,y) es la esquina superior
 * izquierda en coordenadas del VDP: OJO, la línea mostrada es y+1, y el valor
 * y=208 (0xD0) es especial (detiene el resto de sprites); evita esa fila.
 */
void vdp_sprite(uint8_t id, uint8_t x, uint8_t y, uint8_t pattern, uint8_t color);

/* Oculta un sprite concreto / todos los sprites. */
void vdp_sprite_hide(uint8_t id);
void vdp_sprites_clear(void);

/* Espera al inicio del retrazo vertical (vblank). Útil para animar sin tearing. */
void vdp_wait_vsync(void);

#endif /* MULTIEIGHTIES_MSX_VDP_H */
