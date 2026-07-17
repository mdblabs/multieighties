/*
 * games/musicdemo/main.c — demo del reproductor de música (PSG, tracker).
 *
 * Una canción de 3 canales: melodía (A), bajo (B) y un pad (C), reproducida con
 * music_play()/music_tick(). Es el formato que genera el editor de música: tres
 * arrays de eventos por canal + un song_t, y (para varios temas) una tabla SONGS.
 *
 * Eventos por celda:  NT(nota,octava) toca · H mantiene · OFF silencia.
 */
#include <stdint.h>
#include "msx/vdp.h"
#include "msx/psg.h"
#include "msx/music.h"

#define NT(n, o) MUSIC_NOTE(PSG_NOTE(n, o))
#define H        MUSIC_HOLD
#define OFF      MUSIC_OFF

#define ROWS 16

/* Canal A: escala de Do mayor subiendo y bajando (una nota por fila). */
static const uint8_t SONG0_A[ROWS] = {
	NT(NOTE_C,4), NT(NOTE_D,4), NT(NOTE_E,4), NT(NOTE_F,4),
	NT(NOTE_G,4), NT(NOTE_A,4), NT(NOTE_B,4), NT(NOTE_C,5),
	NT(NOTE_B,4), NT(NOTE_A,4), NT(NOTE_G,4), NT(NOTE_F,4),
	NT(NOTE_E,4), NT(NOTE_D,4), NT(NOTE_C,4), OFF,
};

/* Canal B: bajo, una tónica por compás (4 filas), sostenida con H. */
static const uint8_t SONG0_B[ROWS] = {
	NT(NOTE_C,2), H, H, H,
	NT(NOTE_G,2), H, H, H,
	NT(NOTE_C,2), H, H, H,
	NT(NOTE_G,2), H, H, OFF,
};

/* Canal C: pad, dos notas largas sostenidas para oír los 3 canales a la vez. */
static const uint8_t SONG0_C[ROWS] = {
	NT(NOTE_E,3), H, H, H,  H, H, H, H,
	NT(NOTE_G,3), H, H, H,  H, H, H, OFF,
};

static const song_t SONG0 = {
	{ SONG0_A, SONG0_B, SONG0_C },
	ROWS,
	18,        /* frames por fila (~0.3 s a 60 Hz) */
	13         /* volumen de disparo */
};

/* Tabla de pistas: scene->music u otro índice selecciona la canción. */
static const song_t *const SONGS[] = { &SONG0 };
#define SONG_COUNT (sizeof(SONGS) / sizeof(SONGS[0]))

void game_main(void)
{
	vdp_set_mode(VDP_TEXT1);
	vdp_set_color(15, 4);
	vdp_print(4, 2, "MULTIEIGHTIES - MUSICA / PSG");
	vdp_print(4, 4, "TRACKER: 3 CANALES (A/B/C)");

	music_play(SONGS[0]);

	for (;;) {
		vdp_wait_vsync();
		music_tick();
	}
}
