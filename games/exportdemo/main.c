/*
 * games/exportdemo/main.c — ejemplo de uso del assets.h generado.
 *
 * assets.h lo produce la herramienta "Exportar proyecto" (tools/project-export.html)
 * juntando sprites + tileset + escenas + música ya cableados. Aquí se incluye tal
 * cual y se arranca la primera escena. (El assets.h de este demo es una muestra.)
 */
#include <stdint.h>
#include "assets.h"

void game_main(void)
{
	vdp_set_mode(VDP_GRAPHIC1);
	vdp_sprite_config(VDP_SPRITE_16, 0);
	assets_load_sprites();
	assets_start_scene(&SCENE_A);

	for (;;) {
		vdp_wait_vsync();
		music_tick();
	}
}
