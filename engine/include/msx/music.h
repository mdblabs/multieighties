/*
 * msx/music.h — reproductor de música tipo tracker para el PSG (AY-3-8910).
 *
 * Una CANCIÓN ("pista") son 3 canales de tono (A, B, C) — el máximo del
 * hardware — reproducidos por filas a una velocidad fija en frames. Cada canal
 * es un array de 'rows' bytes; cada byte es el evento de esa fila para ese canal:
 *
 *   MUSIC_HOLD (0)   la celda está vacía: mantiene lo que ya sonaba (sostenido)
 *   MUSIC_OFF  (1)   corta el canal (silencio)
 *   >= 2             toca una nota: semitono = valor - MUSIC_NOTE_BASE
 *                    (semitono absoluto como el de PSG_NOTE, ver psg.h)
 *
 * El reproductor es cooperativo: el juego llama a music_tick() una vez por frame
 * (junto a vdp_wait_vsync). La canción se repite en bucle. Es tono puro: ruido y
 * envolvente quedan para una ampliación futura.
 *
 * Un juego con varias pistas suele tener una tabla:  const song_t *const SONGS[];
 * y reproduce la de una escena con  music_play(SONGS[scene->music]);  (es el
 * formato que genera el editor de música de la herramienta web).
 */
#ifndef MULTIEIGHTIES_MSX_MUSIC_H
#define MULTIEIGHTIES_MSX_MUSIC_H

#include <stdint.h>

#define MUSIC_CHANNELS  3      /* A, B, C: límite de tono del AY-3-8910 */

#define MUSIC_HOLD      0      /* mantener (celda vacía)      */
#define MUSIC_OFF       1      /* silenciar el canal          */
#define MUSIC_NOTE_BASE 2      /* nota N -> byte N + BASE      */
#define MUSIC_NOTE(semitone) ((uint8_t)((semitone) + MUSIC_NOTE_BASE))

typedef struct {
	const uint8_t *chan[MUSIC_CHANNELS];  /* 3 canales, cada uno 'rows' bytes */
	uint16_t       rows;                   /* nº de filas de la canción        */
	uint8_t        speed;                  /* frames por fila (tempo); mín. 1  */
	uint8_t        volume;                 /* volumen de disparo (0-15)        */
} song_t;

/* Empieza (o reinicia) una canción; suena en bucle. NULL = silencio. */
void    music_play(const song_t *s);

/* Silencia y detiene la reproducción. */
void    music_stop(void);

/* Avanza un frame. Llamar exactamente una vez por frame (tras vdp_wait_vsync). */
void    music_tick(void);

/* Devuelve 1 si hay una canción sonando, 0 si no. */
uint8_t music_playing(void);

#endif /* MULTIEIGHTIES_MSX_MUSIC_H */
