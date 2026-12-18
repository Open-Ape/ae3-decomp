#include "common.h"

typedef struct {
    u32 unused;
    u32 flags;
    u8 pad[0x80];
    s32 tile;
} Sprite;

s32 func_00288684(s32, const void *);
Sprite *func_002886C0(s32);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_002889A8(Sprite *, f32, f32, f32, f32);
void func_00288BD4(Sprite *, s32, u8);

void func_0020050C(void *self, s32 group, s32 type, const void *name,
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

    texture = func_00288684(group, name);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            Sprite *item = func_002886C0(group);
            s32 tile;

            func_00288AB0(item, texture, 16, 16);
            func_002889A8(item, xs[j], ys[i], xs[j + 1], ys[i + 1]);
            tile = j + i * 3;
            if (tile == 7)
                tile = 1;
            item->tile = tile;
            item->flags &= ~2;
            func_00288BD4(item, type, 1);
        }
    }
}
