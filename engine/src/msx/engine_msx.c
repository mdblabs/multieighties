/*
 * engine_msx.c — backend MSX del motor MULTIEIGHTIES.
 *
 * Implementa el API de engine.h sobre las rutinas de la BIOS del MSX.
 * Se accede a la BIOS llamando directamente a sus direcciones fijas en
 * la pagina 0 (slot 0), que estan disponibles cuando un cartucho arranca.
 *
 * Rutinas BIOS usadas:
 *   INITXT (0x006C) — inicializa el modo texto de 40 columnas (SCREEN 0)
 *                     y borra la pantalla.
 *   CHPUT  (0x00A2) — imprime en pantalla el caracter que hay en A,
 *                     avanzando el cursor.
 */
#include "engine.h"

#define BIOS_INITXT 0x006C
#define BIOS_CHPUT  0x00A2

void eng_init(void)
{
	__asm
		call	BIOS_INITXT
	__endasm;
}

void eng_cls(void)
{
	/* INITXT reinicia el modo texto y, de paso, limpia la pantalla. */
	__asm
		call	BIOS_INITXT
	__endasm;
}

/*
 * eng_puts: recorre la cadena e imprime cada caracter con CHPUT.
 *
 * __z88dk_fastcall hace que el unico argumento (el puntero) llegue en HL,
 * lo que nos permite escribir el bucle en ensamblador sin tocar la pila.
 */
void eng_puts(const char *s) ENG_FASTCALL
{
	(void)s;
	__asm
	00001$:
		ld	a, (hl)		; a = *s
		or	a		; ¿fin de cadena (0)?
		ret	z		; si, volvemos
		push	hl
		call	BIOS_CHPUT	; imprime el caracter en A
		pop	hl
		inc	hl		; ++s
		jr	00001$
	__endasm;
}
