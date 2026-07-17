/*
 * input.c — lectura de joystick (PSG) y teclado (PPI) en MSX.
 *
 * JOYSTICK: el puerto A del PSG (registro 14, entrada) devuelve las direcciones
 * y disparos del joystick seleccionado por el bit 6 del puerto B (registro 15,
 * salida): bit6=0 -> puerto 1, bit6=1 -> puerto 2. Los bits de R14 son activos
 * a nivel bajo (0 = pulsado): 0=arriba 1=abajo 2=izq 3=der 4=disp.1 5=disp.2.
 *
 * TECLADO: matriz leída por el PPI 8255. Se selecciona la fila escribiendo su
 * número (0-10) en los bits 0-3 del puerto C (0xAA) y se leen sus 8 teclas en el
 * puerto B (0xA9), también activas a nivel bajo. Las teclas de cursor y ESPACIO
 * están en la fila 8:  bit7=→ bit6=↓ bit5=↑ bit4=← bit0=ESPACIO.
 *
 * Trabajamos con la interrupción de la BIOS deshabilitada (el motor gestiona el
 * hardware), así que este sondeo manual es el único lector del teclado.
 */
#include "msx/psg.h"
#include "msx/input.h"

/* Puertos del PPI 8255 (teclado) como registros de E/S de SDCC. */
__sfr __at 0xA9 PPI_B;   /* datos de la fila seleccionada (entrada) */
__sfr __at 0xAA PPI_C;   /* bits 0-3: nº de fila (salida)           */

/*
 * Sombra del puerto C: solo tocamos el nibble bajo (selección de fila); el
 * nibble alto controla LED de CAPS, motor de cinta y click, que dejamos en un
 * valor de reposo seguro (0x50).
 */
static uint8_t s_ppic = 0x50;
static uint8_t s_cur;    /* estado del último poll   */
static uint8_t s_prev;   /* estado del poll anterior */

static uint8_t read_joystick(void)
{
	uint8_t r15 = psg_read(15);
	psg_write(15, r15 & ~0x40);            /* bit6=0 -> joystick puerto 1 */
	/* R14 activo a nivel bajo; invertimos y aislamos los 6 bits del joystick.
	   El orden coincide con BTN_UP..BTN_B, así que no hay que remapear. */
	return (uint8_t)(~psg_read(14)) & 0x3F;
}

static uint8_t read_kbd_row8(void)
{
	s_ppic = (uint8_t)((s_ppic & 0xF0) | 8);
	PPI_C = s_ppic;
	return (uint8_t)~PPI_B;                 /* 1 = tecla pulsada */
}

uint8_t input_read(void)
{
	uint8_t m = read_joystick();
	uint8_t k = read_kbd_row8();

	if (k & 0x20) m |= BTN_UP;              /* fila 8 bit5 = ↑       */
	if (k & 0x40) m |= BTN_DOWN;            /* fila 8 bit6 = ↓       */
	if (k & 0x10) m |= BTN_LEFT;            /* fila 8 bit4 = ←       */
	if (k & 0x80) m |= BTN_RIGHT;           /* fila 8 bit7 = →       */
	if (k & 0x01) m |= BTN_A;               /* fila 8 bit0 = ESPACIO */

	return m;
}

void input_poll(void)
{
	s_prev = s_cur;
	s_cur = input_read();
}

uint8_t input_state(void)    { return s_cur; }
uint8_t input_pressed(void)  { return (uint8_t)(s_cur & ~s_prev); }
uint8_t input_released(void) { return (uint8_t)(s_prev & ~s_cur); }
