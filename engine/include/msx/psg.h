/*
 * msx/psg.h — API del generador de sonido PSG AY-3-8910 (MSX).
 *
 * El PSG del MSX tiene 3 canales de tono (A, B, C), un generador de ruido
 * compartido y un generador de envolvente. Se accede por los puertos:
 *   0xA0  selección de registro (0-15)
 *   0xA1  escritura de dato
 *   0xA2  lectura de dato
 *
 * Reloj del PSG en MSX: 3.579545 MHz / 2 = 1.7897725 MHz.
 * Frecuencia de un tono = reloj / (16 * periodo)  =>  periodo = 111861 / Hz.
 *
 * Módulo específico de MSX (el núcleo portable está en engine.h).
 */
#ifndef MULTIEIGHTIES_MSX_PSG_H
#define MULTIEIGHTIES_MSX_PSG_H

#include <stdint.h>

/* Canales de tono. */
#define PSG_A 0
#define PSG_B 1
#define PSG_C 2

/* Nombres de nota (semitonos dentro de una octava, C..B). */
enum {
	NOTE_C = 0, NOTE_CS, NOTE_D,  NOTE_DS, NOTE_E,  NOTE_F,
	NOTE_FS,    NOTE_G,  NOTE_GS, NOTE_A,  NOTE_AS, NOTE_B
};

/* Índice de semitono absoluto para psg_note(): octava 1 = la más grave. */
#define PSG_NOTE(name, octave) ((uint8_t)((name) + ((octave) - 1) * 12))

/* Acceso de bajo nivel a un registro del PSG (0-13). */
void    psg_write(uint8_t reg, uint8_t val);
uint8_t psg_read(uint8_t reg);

/* Silencia todo: volúmenes a 0 y todos los canales deshabilitados. */
void psg_silence(void);

/* Fija el periodo de tono (12 bits) de un canal. */
void psg_tone(uint8_t channel, uint16_t period);

/*
 * Toca una nota en un canal fijando su periodo de tono. 'semitone' es un índice
 * absoluto (usa la macro PSG_NOTE); p.ej. PSG_NOTE(NOTE_A, 4) = La central (440 Hz).
 */
void psg_note(uint8_t channel, uint8_t semitone);

/* Volumen de un canal (0-15). Valor 16 (0x10) = controlado por la envolvente. */
void psg_volume(uint8_t channel, uint8_t vol);

/* Habilita/deshabilita el tono / el ruido de un canal (actualiza el mezclador). */
void psg_tone_enable(uint8_t channel, uint8_t on);
void psg_noise_enable(uint8_t channel, uint8_t on);

/* Periodo del generador de ruido (0-31). */
void psg_noise(uint8_t period);

/* Envolvente: periodo (16 bits) y forma (0-15). Para usarla, pon el volumen a 16. */
void psg_envelope(uint16_t period, uint8_t shape);

#endif /* MULTIEIGHTIES_MSX_PSG_H */
