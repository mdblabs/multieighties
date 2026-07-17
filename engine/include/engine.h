/*
 * MULTIEIGHTIES — motor de videojuegos retro multi-target (MSX / NES)
 *
 * engine.h: API pública, independiente de plataforma.
 *
 * El código del juego usa SOLO estas funciones. Cada plataforma
 * (MSX, NES) implementa este contrato en su propio backend, de modo
 * que el mismo main.c compila para cualquiera de las dos máquinas.
 */
#ifndef MULTIEIGHTIES_ENGINE_H
#define MULTIEIGHTIES_ENGINE_H

/*
 * Convención de llamada específica de plataforma.
 *
 * En Z80 (MSX) marcamos las funciones que reciben un único argumento con
 * __z88dk_fastcall para que ese argumento llegue en HL, lo que permite
 * implementarlas en ensamblador sin tocar la pila. En cualquier otra
 * plataforma la macro es un no-op, de modo que el header sigue siendo
 * portable.
 */
#ifdef __SDCC_z80
#define ENG_FASTCALL __z88dk_fastcall
#else
#define ENG_FASTCALL
#endif

/* Inicializa el subsistema de vídeo en un modo de texto y borra pantalla. */
void eng_init(void);

/* Borra la pantalla. */
void eng_cls(void);

/* Escribe una cadena terminada en '\0' en la posición actual del cursor. */
void eng_puts(const char *s) ENG_FASTCALL;

/*
 * Punto de entrada del juego, implementado por el usuario en games/<juego>/main.c
 * El arranque específico de cada plataforma llama aquí tras inicializar el hardware.
 */
void game_main(void);

#endif /* MULTIEIGHTIES_ENGINE_H */
