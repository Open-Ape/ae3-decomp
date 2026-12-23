#include "common.h"

typedef int Words __attribute__((vector_size(16)));

/* Packs two floats into the low half of a quadword register. */
static inline u128 pair(f32 x, f32 y)
{
    u128 r;
    /* matching device: the compiler has no packing operation for floats held in general registers. */
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

/* Joins two pairs into one vector. */
static inline u128 join(u128 xy, u128 zw)
{
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

struct Resource {
    u8 pad[4];
    s32 handle;
};
struct Source {
    virtual void slot0();
    virtual void slot1();
    virtual Resource *resource();
};
struct Bounds {
    f32 left, top, right, bottom;
};
struct Sprite {
    void *colors;
    Source *source;
    Bounds *bounds;
    s32 mode;
    const Words *color;
    s32 style;
    f32 depth;
};
struct Painter {
    u8 pad[0x264];
    s32 packet;
    s32 textures;
    s32 clut;
};

extern "C" {
extern u64 D_0063D770[][2];
/* matching device: packets are plain addresses here; the definition takes a table pointer. */
s32 func_003AFB68(s32, s32);
/* matching device: packets are plain addresses here; the definition returns a pointer. */
s32 func_003AFE00(s32, s32);
/* matching device: packets are plain addresses here; the definition takes and returns a pointer to the words it writes. */
s32 func_003AFE58(s32, u64, u64);
s32 func_003BAF58(s32);
s32 func_00254638(s32, s32, s32, const u128 *, Words, void *, s32, f32);
/* matching device: packets are plain addresses here; the definition takes integers and returns a pointer. */
s32 func_003B2420(s32, s32, s32, const u128 *, const Words *, void *, s32);
}

/* Appends the sprite's four corners to the packet, once or twice depending on its style. */
extern "C" void func_001691BC(Painter *self, Sprite *sprite, s32 points)
{
    s32 packet = self->packet;
    if (packet) {
        packet = func_003AFE00(packet, func_003AFB68(self->textures, sprite->source->resource()->handle));
        packet = func_003AFE58(packet, 0x47, 0x51001);

        Bounds *bounds = sprite->bounds;
        u128 corners[4];
        u128 zw = pair(1.0f, 0.0f);
        f32 bottom = bounds->bottom, right = bounds->right, top = bounds->top, left = bounds->left;
        corners[0] = join(pair(left, bottom), zw);
        corners[1] = join(pair(left, top), zw);
        corners[2] = join(pair(right, bottom), zw);
        corners[3] = join(pair(right, top), zw);

        s32 passes = 2;
        if (sprite->style < 6)
            passes = 1;
        for (s32 i = 0; i < passes; i++) {
            u64 setting = D_0063D770[sprite->style][i];
            packet = func_003AFE58(packet, 0x42, setting);
            if (sprite->mode == 1)
                packet = func_00254638(packet, points, 4, corners, *sprite->color, sprite->colors,
                                       func_003BAF58(self->clut), sprite->depth);
            else
                packet = func_003B2420(packet, points, 4, corners, sprite->color, sprite->colors, 0);
        }
        self->packet = packet;
    }
}
