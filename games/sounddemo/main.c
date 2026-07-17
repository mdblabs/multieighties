/*
 * games/sounddemo/main.c — demo de sonido con el PSG del MSX.
 *
 * Normal: toca una melodía en el canal A con un bajo en el canal B, con la
 * base de tiempo del retrazo vertical (vdp_wait_vsync).
 *
 * Con -DTONE_TEST reproduce un La4 (440 Hz) constante en el canal A, útil para
 * verificar automáticamente la frecuencia grabando el audio del emulador.
 */
#include <stdint.h>
#include "msx/vdp.h"
#include "msx/psg.h"

static void wait_frames(uint8_t n)
{
	while (n--)
		vdp_wait_vsync();
}

#ifdef TONE_TEST

void game_main(void)
{
	vdp_set_mode(VDP_TEXT1);
	psg_silence();
	psg_volume(PSG_A, 15);
	psg_tone_enable(PSG_A, 1);
	psg_note(PSG_A, PSG_NOTE(NOTE_A, 4));   /* La central: 440 Hz, periodo 254 */
	for (;;)
		;
}

#else

/* Melodía (semitonos): escala de Do mayor subiendo y una vuelta. */
static const uint8_t melody[] = {
	PSG_NOTE(NOTE_C, 4), PSG_NOTE(NOTE_D, 4), PSG_NOTE(NOTE_E, 4), PSG_NOTE(NOTE_F, 4),
	PSG_NOTE(NOTE_G, 4), PSG_NOTE(NOTE_A, 4), PSG_NOTE(NOTE_B, 4), PSG_NOTE(NOTE_C, 5),
	PSG_NOTE(NOTE_B, 4), PSG_NOTE(NOTE_A, 4), PSG_NOTE(NOTE_G, 4), PSG_NOTE(NOTE_F, 4),
	PSG_NOTE(NOTE_E, 4), PSG_NOTE(NOTE_D, 4), PSG_NOTE(NOTE_C, 4), PSG_NOTE(NOTE_C, 4),
};

/* Bajo en el canal B: la tónica una octava/dos por debajo por cada compás. */
static const uint8_t bass[] = {
	PSG_NOTE(NOTE_C, 2), PSG_NOTE(NOTE_G, 2),
	PSG_NOTE(NOTE_C, 2), PSG_NOTE(NOTE_G, 2),
};

void game_main(void)
{
	uint8_t i;

	vdp_set_mode(VDP_TEXT1);
	vdp_set_color(15, 4);
	vdp_print(4, 2, "MULTIEIGHTIES - SONIDO / PSG");
	vdp_print(4, 4, "AY-3-8910: melodia (A) + bajo (B)");

	psg_silence();
	psg_volume(PSG_A, 13);
	psg_volume(PSG_B, 9);
	psg_tone_enable(PSG_A, 1);
	psg_tone_enable(PSG_B, 1);

	for (i = 0;; i++) {
		if (i >= sizeof(melody))
			i = 0;
		if ((i & 3) == 0)
			psg_note(PSG_B, bass[(i >> 2) & 3]);
		psg_note(PSG_A, melody[i]);
		wait_frames(18);            /* ~0.3 s por nota a 60 Hz */
	}
}

#endif
