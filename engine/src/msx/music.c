/*
 * music.c — reproductor tracker sobre el PSG (ver msx/music.h).
 *
 * Mantiene una fila actual y un contador de frames. Cada 'speed' frames avanza
 * a la fila siguiente (con bucle al final) y aplica el evento de cada canal.
 * Se apoya por completo en las primitivas de psg.h.
 */
#include "msx/psg.h"
#include "msx/music.h"

static const song_t *s_song;   /* canción actual (NULL = parada) */
static uint16_t s_row;         /* fila actual                    */
static uint8_t  s_ctr;         /* frames transcurridos en la fila */

static void apply_row(void)
{
	uint8_t ch;
	for (ch = 0; ch < MUSIC_CHANNELS; ch++) {
		uint8_t ev = s_song->chan[ch][s_row];
		if (ev == MUSIC_HOLD)
			continue;                     /* sostiene lo que suene */
		if (ev == MUSIC_OFF) {
			psg_volume(ch, 0);
			psg_tone_enable(ch, 0);
		} else {
			psg_note(ch, (uint8_t)(ev - MUSIC_NOTE_BASE));
			psg_tone_enable(ch, 1);
			psg_volume(ch, s_song->volume & 0x0F);
		}
	}
}

void music_play(const song_t *s)
{
	psg_silence();
	s_song = s;
	s_row = 0;
	s_ctr = 0;
	if (s && s->rows)
		apply_row();                      /* aplica la primera fila ya */
}

void music_stop(void)
{
	s_song = 0;
	psg_silence();
}

void music_tick(void)
{
	uint8_t speed;

	if (!s_song)
		return;

	speed = s_song->speed ? s_song->speed : 1;   /* evita speed 0 */
	if (++s_ctr < speed)
		return;

	s_ctr = 0;
	if (++s_row >= s_song->rows)
		s_row = 0;                        /* bucle */
	apply_row();
}

uint8_t music_playing(void)
{
	return s_song != 0;
}
