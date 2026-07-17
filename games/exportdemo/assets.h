#ifndef MULTIEIGHTIES_ASSETS_H
#define MULTIEIGHTIES_ASSETS_H
#include <stdint.h>
#include "msx/vdp.h"
#include "msx/tileset.h"
#include "msx/tilemap.h"
#include "msx/scene.h"
#include "msx/psg.h"
#include "msx/music.h"

/* ===== SPRITES ===== */
static const uint8_t SHIP[32] = { 0x01,0x80,0x01,0x80,0x03,0xC0,0x03,0xC0,0x07,0xE0,0x07,0xE0,0x0F,0xF0,0x0F,0xF0,0x1F,0xF8,0x1F,0xF8,0x3F,0xFC,0x3F,0xFC,0x7F,0xFE,0x7F,0xFE,0x66,0x66,0xC6,0x63 };
#define PAT_SHIP 0
static void assets_load_sprites(void)
{
	vdp_sprite_pattern16(0, SHIP);
}

/* ===== TILESET ===== */
static const uint8_t TILE_PATTERNS[3 * 8] = {
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,  /* #0 */
	0xFF,0x81,0xBD,0xA5,0xA5,0xBD,0x81,0xFF,  /* #1 */
	0x55,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,  /* #2 */
};
static const uint8_t TILE_COLORS[32] = {
	VDP_COLOR(15,4), VDP_COLOR(15,1), VDP_COLOR(2,12), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1),
	VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1),
	VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1),
	VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1), VDP_COLOR(15,1),
};
static const tileset_t TILESET = { 3, TILE_PATTERNS, TILE_COLORS };

/* ===== ESCENAS ===== */
static const uint8_t MAP_SCENE_A[4 * 8] = {
	0,0,0,0,0,0,0,0,
	0,1,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,
	2,2,2,2,2,2,2,2,
};
static const scene_sprite_t MOBS_SCENE_A[1] = {
	{ 40, 80, 0, 11 },
};

static const uint8_t MAP_SCENE_B[4 * 8] = {
	0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,
	2,2,2,2,2,2,2,2,
};

extern const scene_t SCENE_A;
extern const scene_t SCENE_B;

const scene_t SCENE_A = {
	&TILESET, MAP_SCENE_A, 8, 4, MOBS_SCENE_A, 1, 1,
	{ 0, 0, 0, &SCENE_B }
};
const scene_t SCENE_B = {
	&TILESET, MAP_SCENE_B, 8, 4, 0, 0, 0,
	{ 0, 0, &SCENE_A, 0 }
};

/* ===== MUSICA ===== */
static const uint8_t SONG0_A[4] = {
	MUSIC_NOTE(45), MUSIC_HOLD, MUSIC_NOTE(47), MUSIC_OFF };
static const uint8_t SONG0_B[4] = {
	MUSIC_NOTE(21), MUSIC_HOLD, MUSIC_HOLD, MUSIC_OFF };
static const uint8_t SONG0_C[4] = {
	MUSIC_HOLD, MUSIC_HOLD, MUSIC_HOLD, MUSIC_HOLD };
static const song_t SONG0 = { { SONG0_A, SONG0_B, SONG0_C }, 4, 8, 13 };

static const song_t *const SONGS[] = {
	&SONG0
};
#define SONG_COUNT 1

static void assets_start_scene(const scene_t *sc)
{
	scene_load(sc);
	if (sc->music && sc->music <= SONG_COUNT) music_play(SONGS[sc->music - 1]);
	else music_stop();
}

#endif /* MULTIEIGHTIES_ASSETS_H */
