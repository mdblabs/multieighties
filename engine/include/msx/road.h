/*
 * msx/road.h — motor de carretera pseudo-3D (estilo coches/motos) para MSX1.
 *
 * Renderiza, sobre tiles de GRAPHIC1, una carretera con PERSPECTIVA (estrecha
 * en el horizonte, ancha delante), CURVAS y COLINAS, a partir de una PISTA
 * definida por segmentos. Las bandas laterales y la línea central se desplazan
 * con el avance -> sensación de velocidad.
 *
 * Todo es configurable vía road_config_t: geometría, colores, ganancias de
 * curva/colina, densidad de bandas y número de líneas de carril.
 *
 * Uso típico:
 *   road_init(&cfg);
 *   road_track(segs, n);
 *   for(;;){ vdp_wait_vsync(); road_render(pos, steer); pos += speed; }
 */
#ifndef MULTIEIGHTIES_MSX_ROAD_H
#define MULTIEIGHTIES_MSX_ROAD_H

#include <stdint.h>

/* Segmento de pista. La suma de 'length' de todos los segmentos debe ser <=255. */
typedef struct {
	uint8_t length;   /* longitud en unidades de profundidad (z)          */
	int8_t  curve;    /* curvatura: <0 izquierda, 0 recto, >0 derecha     */
	int8_t  hill;     /* pendiente:  <0 baja,      0 llano, >0 sube        */
} road_seg_t;

/* Configuración del renderizador. */
typedef struct {
	uint8_t horizon;     /* fila base del horizonte (0..20)                */
	uint8_t near_hw;     /* semiancho (tiles) de la carretera al frente    */
	uint8_t far_hw;      /* semiancho (tiles) en el horizonte              */
	uint8_t curve_gain;  /* intensidad de las curvas (0 = recto)           */
	uint8_t hill_gain;   /* intensidad del cabeceo por colinas (0 = plano) */
	uint8_t stripe;      /* densidad de bandas: desplazamiento de bits 1..4 */
	uint8_t lanes;       /* líneas de carril interiores: 0, 1 (centro) o 2  */
	/* Colores de la paleta MSX (0-15). */
	uint8_t c_sky, c_grass1, c_grass2, c_road, c_rumble1, c_rumble2, c_line;
} road_config_t;

/* Inicializa vídeo (GRAPHIC1), tiles, colores y cielo según 'cfg'. */
void road_init(const road_config_t *cfg);

/* Define la pista (cíclica). 'n' segmentos; suma de longitudes <= 255. */
void road_track(const road_seg_t *segs, uint8_t n);

/*
 * Dibuja un fotograma de la carretera para la posición de avance 'pos'
 * (aumenta con la velocidad) y un desplazamiento lateral 'steer' del jugador
 * (en tiles; >0 mueve la carretera a la izquierda, como si giraras a la derecha).
 */
void road_render(uint16_t pos, int8_t steer);

#endif /* MULTIEIGHTIES_MSX_ROAD_H */
