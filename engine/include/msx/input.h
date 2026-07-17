/*
 * msx/input.h — lectura de mandos: joystick + teclado (MSX).
 *
 * Combina en una sola máscara de botones el joystick del puerto 1 (leído por los
 * puertos de E/S del PSG, R14/R15) y las teclas de cursor + barra espaciadora
 * (leídas por la matriz del teclado del PPI 8255). Así el juego funciona con
 * joystick o con teclado indistintamente.
 *
 * La máscara usa un bit por botón; bit a 1 = pulsado. Para lógica de "recién
 * pulsado / recién soltado" usa input_poll() una vez por frame y luego
 * input_pressed()/input_released() (detección de flancos).
 *
 * Este es el "input"; el "output" del motor son el vídeo (vdp.h) y el sonido
 * (psg.h/music.h), que ya existen.
 */
#ifndef MULTIEIGHTIES_MSX_INPUT_H
#define MULTIEIGHTIES_MSX_INPUT_H

#include <stdint.h>

#define BTN_UP     0x01
#define BTN_DOWN   0x02
#define BTN_LEFT   0x04
#define BTN_RIGHT  0x08
#define BTN_A      0x10   /* disparo 1 / barra espaciadora */
#define BTN_B      0x20   /* disparo 2                     */

/*
 * Lee y devuelve el estado instantáneo (joystick 1 OR teclado). No guarda
 * historial; para flancos usa input_poll()+input_pressed().
 */
uint8_t input_read(void);

/* Muestrea el estado y recuerda el anterior. Llama una vez por frame. */
void    input_poll(void);

/* Botones mantenidos en el último input_poll(). */
uint8_t input_state(void);

/* Botones que han pasado de sueltos a pulsados en este input_poll(). */
uint8_t input_pressed(void);

/* Botones que han pasado de pulsados a sueltos en este input_poll(). */
uint8_t input_released(void);

#endif /* MULTIEIGHTIES_MSX_INPUT_H */
