/*
 * games/hello/main.c — "Hola mundo" de ejemplo.
 *
 * Este archivo NO sabe nada de MSX ni de NES: usa solo el API de
 * engine.h. El mismo codigo deberia compilar para ambas plataformas.
 */
#include "engine.h"

void game_main(void)
{
	eng_init();
	eng_puts("HELLO WORLD MULTIEIGHTIES!");
}
