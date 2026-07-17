/*
 * msx/scene.h — escenarios (pantallas de juego) conectados en un grafo.
 *
 * Un escenario reúne todo lo que hace falta para pintar una pantalla:
 *   - un tileset (patrones + color de grupo)         -> msx/tileset.h
 *   - un mapa de tiles (qué tile va en cada celda)    -> msx/tilemap.h
 *   - una lista de sprites colocados (enemigos, etc.)
 *   - una pista de música (índice; reservado para el futuro reproductor PSG)
 *
 * Los escenarios se conectan entre sí por SALIDAS DIRECCIONALES: cada escena
 * tiene hasta cuatro vecinas (arriba, abajo, izquierda, derecha). El grafo se
 * materializa como punteros entre structs 'scene_t': seguir una salida es leer
 * un puntero (scene_exit), y una salida sin destino es NULL.
 *
 * Este es el formato que genera el editor de escenarios de la herramienta web.
 */
#ifndef MULTIEIGHTIES_MSX_SCENE_H
#define MULTIEIGHTIES_MSX_SCENE_H

#include <stdint.h>
#include "msx/tileset.h"

/* Direcciones de salida (índices del array 'exits'). */
typedef enum {
	SCENE_UP    = 0,
	SCENE_DOWN  = 1,
	SCENE_LEFT  = 2,
	SCENE_RIGHT = 3
} scene_dir_t;

#define SCENE_EXITS 4

/* Un sprite colocado dentro de un escenario. */
typedef struct {
	uint8_t x;         /* posición X en coordenadas del VDP (esquina sup-izq) */
	uint8_t y;         /* posición Y en coordenadas del VDP                    */
	uint8_t pattern;   /* nº de patrón del sprite (ver vdp_sprite_pattern*)    */
	uint8_t color;     /* color 1-15 (0 = transparente)                        */
} scene_sprite_t;

/*
 * Un escenario. 'exits' apunta a las escenas vecinas (NULL = sin salida en esa
 * dirección). Al ser autorreferente, las escenas de un mismo grafo se declaran
 * primero (forward) y se definen después; el editor lo genera automáticamente.
 */
typedef struct scene {
	const tileset_t      *tiles;         /* tileset de la pantalla        */
	const uint8_t        *map;           /* mapa row-major (map_w*map_h)  */
	uint16_t              map_w;          /* ancho del mapa en tiles       */
	uint8_t               map_h;          /* alto del mapa en tiles        */
	const scene_sprite_t *sprites;        /* sprites colocados (o NULL)    */
	uint8_t               sprite_count;   /* número de sprites             */
	uint8_t               music;          /* pista de música (0 = ninguna) */
	const struct scene   *exits[SCENE_EXITS];  /* vecinas por dirección    */
} scene_t;

/*
 * Pinta el escenario en la pantalla actual (debe estar ya en GRAPHIC1):
 * carga el tileset, fija y dibuja el mapa con la cámara en el origen, y coloca
 * los sprites (limpia antes todos los sprites). No cambia el modo de vídeo ni
 * la configuración de tamaño de sprite: eso lo decide el juego antes de llamar.
 */
void scene_load(const scene_t *s);

/*
 * Devuelve la escena vecina en la dirección 'dir', o NULL si no hay salida.
 * Es el "siguiente puntero" del grafo enlazado de escenas.
 */
const scene_t *scene_exit(const scene_t *s, scene_dir_t dir);

#endif /* MULTIEIGHTIES_MSX_SCENE_H */
