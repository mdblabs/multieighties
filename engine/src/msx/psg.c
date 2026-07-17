/*
 * psg.c — implementación del PSG AY-3-8910 (MSX) por acceso directo a puertos.
 *
 * Mapa de registros del PSG:
 *   R0/R1   periodo de tono canal A (fino / grueso 4 bits)
 *   R2/R3   periodo de tono canal B
 *   R4/R5   periodo de tono canal C
 *   R6      periodo de ruido (5 bits)
 *   R7      mezclador: bit0-2 tono A/B/C off, bit3-5 ruido A/B/C off,
 *           bit6-7 dirección de los puertos de E/S (en MSX: 0x80)
 *   R8/R9/R10  volumen A/B/C (bit0-3), bit4 = usar envolvente
 *   R11/R12 periodo de envolvente
 *   R13     forma de envolvente
 *   R14/R15 puertos de E/S (joystick/teclado): NO tocar aquí
 */
#include "msx/psg.h"

/* Puertos del PSG como registros de E/S de SDCC. */
__sfr __at 0xA0 PSG_ADDR;   /* selección de registro */
__sfr __at 0xA1 PSG_WR;     /* escritura de dato      */
__sfr __at 0xA2 PSG_RD;     /* lectura de dato        */

/*
 * Bits 6-7 del mezclador = dirección de los puertos de E/S del PSG. En el MSX
 * el puerto A es entrada (lectura de joystick) y el B salida, por lo que estos
 * bits deben valer 10b: base 0x80. Partimos con todos los canales silenciados.
 */
#define MIXER_IO 0x80
static uint8_t s_mixer = MIXER_IO | 0x3F;   /* tono y ruido off en A/B/C */

/*
 * Periodos de tono para la octava 1 (la más grave), semitonos C..B. Para
 * octavas superiores se desplaza a la derecha (cada octava divide el periodo
 * por 2). Se guarda la octava grave porque es la de mayor precisión.
 *   periodo = 111861 / frecuencia
 */
static const uint16_t NOTE_PERIOD[12] = {
	3421, 3229, 3047, 2876, 2715, 2562,   /* C  C# D  D# E  F  */
	2419, 2283, 2155, 2034, 1920, 1812    /* F# G  G# A  A# B  */
};

void psg_write(uint8_t reg, uint8_t val)
{
	PSG_ADDR = reg;
	PSG_WR = val;
}

uint8_t psg_read(uint8_t reg)
{
	PSG_ADDR = reg;
	return PSG_RD;
}

void psg_silence(void)
{
	psg_write(8, 0);            /* volumen A = 0 */
	psg_write(9, 0);            /* volumen B = 0 */
	psg_write(10, 0);           /* volumen C = 0 */
	s_mixer = MIXER_IO | 0x3F;  /* todo off      */
	psg_write(7, s_mixer);
}

void psg_tone(uint8_t channel, uint16_t period)
{
	uint8_t reg = channel << 1;               /* A=0, B=2, C=4 */
	psg_write(reg, (uint8_t)period);
	psg_write(reg + 1, (uint8_t)(period >> 8) & 0x0F);
}

void psg_note(uint8_t channel, uint8_t semitone)
{
	uint16_t period = NOTE_PERIOD[semitone % 12] >> (semitone / 12);
	psg_tone(channel, period);
}

void psg_volume(uint8_t channel, uint8_t vol)
{
	psg_write(8 + channel, vol & 0x1F);
}

void psg_tone_enable(uint8_t channel, uint8_t on)
{
	uint8_t bit = 1 << channel;               /* bits 0-2 */
	if (on)
		s_mixer &= ~bit;
	else
		s_mixer |= bit;
	psg_write(7, s_mixer);
}

void psg_noise_enable(uint8_t channel, uint8_t on)
{
	uint8_t bit = 1 << (channel + 3);         /* bits 3-5 */
	if (on)
		s_mixer &= ~bit;
	else
		s_mixer |= bit;
	psg_write(7, s_mixer);
}

void psg_noise(uint8_t period)
{
	psg_write(6, period & 0x1F);
}

void psg_envelope(uint16_t period, uint8_t shape)
{
	psg_write(11, (uint8_t)period);
	psg_write(12, (uint8_t)(period >> 8));
	psg_write(13, shape & 0x0F);
}
