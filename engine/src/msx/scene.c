/*
 * scene.c — carga y navegación de escenarios (ver msx/scene.h).
 *
 * scene_load compone la pantalla apoyándose en los módulos ya existentes:
 * tileset_load (tileset.h), map_set/map_draw (tilemap.h) y vdp_sprite (vdp.h).
 * La música se guarda como dato en el escenario pero aún no se reproduce (el
 * reproductor PSG es un módulo futuro).
 */
#include "msx/vdp.h"
#include "msx/tilemap.h"
#include "msx/scene.h"

void scene_load(const scene_t *s)
{
	uint8_t i;

	tileset_load(s->tiles);
	map_set(s->map, s->map_w, s->map_h);
	map_draw(0, 0);

	vdp_sprites_clear();
	for (i = 0; i < s->sprite_count; i++)
		vdp_sprite(i, s->sprites[i].x, s->sprites[i].y,
		           s->sprites[i].pattern, s->sprites[i].color);
}

const scene_t *scene_exit(const scene_t *s, scene_dir_t dir)
{
	return s->exits[dir];
}
