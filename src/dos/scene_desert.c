// SPDX-License-Identifier: GPL-3.0-or-later
/* scene_desert.c - where Desert Strike (DOS, CD) keeps its world. See scene.h. */
#include "scene.h"
#include "rec.h"

/* The map: blocks of 64x64 tiles, 12 in a row whatever the level; a tile is 8x8 pixels. */
static uint32_t base, table;
static void ids(int tx, int ty, int n, uint16_t *to)
{
    while (n > 0) {
        const uint32_t seg = scene_word((uint16_t)(table + (uint32_t)(ty >> 6) * 24 + (uint32_t)(tx >> 6) * 2)) + base;
        const int k = 64 - (tx & 63) < n ? 64 - (tx & 63) : n;
        rd_block((uint8_t *)to, (seg << 4 & 0xfffff) + (uint32_t)((ty & 63) * 128 + (tx & 63) * 2), (uint32_t)k * 2);
        to += k; tx += k; n -= k;
    }
}
static uint32_t first(uint32_t n) { return n << 6; }
static void draw(uint8_t *to, const uint8_t *p, uint32_t n)
{
    int r;
    (void)n;
    for (r = 0; r < 8; r++) memcpy(to + r * SCENE_W, p + r * 8, 8);
}
static void map(const SceneGame *g, Scene *s)
{
    const SceneTiles t = {8, (uint32_t)(uint16_t)(scene_map_ptr((uint16_t)scene_word(0xaf6c)) + 1) << 4, ids, first, draw};
    (void)g;
    base = scene_word(0xaf6e);
    table = scene_word((uint16_t)(0xb10c + scene_word(0x664a) * 2));
    scene_tiles(s, &t);
}

const SceneGame scene_game = {
    .list = 0xdb00, .list_static = 0xdc16, .list_moving = 0xdddf, .background = 0xeca0, .replay = 0x142f, .replayed = 0x1434,
    .add_block = 0xd5e3, .map_ptr = 0x0252, .sprite = 0x0ef25c14, .replay_fn = 0x0ef2635c, .static_at = 6,
    .w = 0x8b8, .h = 0x8ba, .pitch = 0x8c6, .offset = 0x8c8, .seg = 0x8ca, .cam_x = 0x5d52, .cam_y = 0x5d54, .org_x = 0x1c22, .org_y = 0x1c24,
    .free_seg = 2, .queue_seg = 0x1d52, .queue_n = 0x1d54, .queue_max = 0x1d56, .sort_n = 0x6990, .statics = 0x68e0,
    .head_arg = 0x258a, .block_arg = 0x25a0, .blocks = 0x68b4, .blocks_now = 0x68ee,
    .emit_static = 0xe170, .emit_moving = 0xe740, .map = map};

const struct RecIdle rec_idle[] = {
    {0x137e, false}, {0x1388, false}, {0x1476, false}, {0x15d3, false}, {0x1f7f, false}, {0x3a90, false}, {0x3dc3, false}, {0x3dd6, false}, {0x3ece, false}, {0x42b1, false},
    {0x0a80, true}, {0x0a85, true}, {0x0a96, true}, {0x0a9b, true}, {0x0b38, true}, {0x0b3d, true}, {0x0eab, true}, {0, false}};

/* the music device the player chose in the options: 0 none, 1 AdLib, 2 Sound Blaster, 3 MT-32, 4 Sound Canvas */
const uint32_t dos_music_at = 0x1532 * 16 + 0x2329;     /* data segment, from where the program is loaded */
