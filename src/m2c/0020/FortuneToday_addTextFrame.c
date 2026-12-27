#include "common.h"

typedef struct {
    u32 unused;
    u32 flags;
    u8 pad[0x80];
    s32 tile;
} Sprite;

s32 spriteLayers_findTexture(s32, const void *);
Sprite *spriteLayers_newSprite(s32);
void Sprite_setTexture(Sprite *, s32, s32, s32);
void Sprite_setRect(Sprite *, f32, f32, f32, f32);
void Sprite_setPriority(Sprite *, s32, u8);

/* Puts a frame of nine sprites with 16 pixel corners around the place of a text on the result page of the day. */
void FortuneToday_addTextFrame(void *self, s32 group, s32 type, const void *name,
                   f32 x, f32 y, f32 width, f32 height, s32 unused)
{
    f32 xs[4], ys[4];
    s32 i, j, texture;

    xs[0] = x;
    xs[1] = x + 0.03125f;
    xs[2] = xs[1] + (width - 32.0f) * 0.001953125f;
    xs[3] = xs[2] + 0.03125f;
    ys[0] = y;
    ys[1] = y + 0.035714284f;
    ys[2] = ys[1] + (height - 32.0f) * 0.0022321427f;
    ys[3] = ys[2] + 0.035714284f;

    texture = spriteLayers_findTexture(group, name);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            Sprite *item = spriteLayers_newSprite(group);
            s32 tile;

            Sprite_setTexture(item, texture, 16, 16);
            Sprite_setRect(item, xs[j], ys[i], xs[j + 1], ys[i + 1]);
            tile = j + i * 3;
            if (tile == 7)
                tile = 1;
            item->tile = tile;
            item->flags &= ~2;
            Sprite_setPriority(item, type, 1);
        }
    }
}
