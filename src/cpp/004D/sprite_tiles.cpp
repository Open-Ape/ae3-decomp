#include "common.h"

/* Layout inferred from the image setup, position and color stores. */
struct Sprite {
    s32 id;
    u32 flags;
    f32 x, y, cx, cy;
    u8 pad18[0x64 - 0x18];
    f32 u0, v0, u1, v1;
    u32 colors[4];

    void tint(u32 c) {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
};

extern "C" {
Sprite *func_002886C0(s32);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_00288BD4(Sprite *, s32, u8);
extern s32 D_006478C0, D_006478C4;
}


static inline void setTint(Sprite *s, f32 red, f32 shade)
{
    u32 c = (u8)(s32)(shade * 128.0f);
    u32 r = (u8)(s32)(red * 128.0f);
    if (!r)
        r = 1;
    s->tint((c << 24) | (c << 16) | (c << 8) | r);
}

extern "C" void func_004D5BD8(void *, f32 x, f32 y, f32 dx, f32 dy, f32 w, f32 h,
                              f32 red, f32 shade, s32 column, s32 row)
{
    if (!(s32)w || !(s32)h)
        return;
    Sprite *s = func_002886C0(20);
    if (!s)
        return;
    func_00288AB0(s, D_006478C0, (s32)w, (s32)h);
    s->flags |= 2;
    func_00288BD4(s, 3, 1);
    s->x = x + dx - w * 0.5f;
    s->y = y + dy - h * 0.5f;

    setTint(s, red, shade);

    f32 left = column * 25.4f;
    s->u0 = left * (1.0f / 256.0f);
    s->v0 = row * 0.5f;
    s->u1 = (left + 25.4f) * (1.0f / 256.0f);
    s->v1 = (row + 1.0f) * 0.5f;
}

extern "C" void func_004D5DBC(void *, f32 x, f32 y, f32 dx, f32 dy, f32 w, f32 h,
                              f32 red, f32 shade, s32 alt)
{
    if (!(s32)w || !(s32)h)
        return;
    Sprite *s = func_002886C0(20);
    if (!s)
        return;
    func_00288AB0(s, D_006478C4, (s32)w, (s32)h);
    s->flags |= 2;
    func_00288BD4(s, 3, 1);
    s->x = x + dx - w * 0.5f;
    s->y = y + dy - h * 0.5f;

    setTint(s, red, shade);
    if (!alt) {
        f32 zero = 0.0f;
        s->u0 = zero;
        s->v0 = zero;
        s->u1 = 0.46875f;
        s->v1 = 0.5f;
    } else {
        s->u0 = 0;
        s->v0 = 0.5f;
        s->u1 = 0.625f;
        s->v1 = 1.0f;
    }
}
