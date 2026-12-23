#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* the game's Vec4(x, y, z, w) (zw pair first, as func_0044BA18) */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

int func_00335F9C(void *);

typedef struct {
    u8 pad[0xD0];
    u128 qD0;
    u8 padE0[0x48C - 0xE0];
    u32 flags;
} Body;

typedef struct {
    u8 pad[0x20];
    Body *body;
    s32 f24;
} Object;

int func_0059C31C(Object *self)
{
    Body *b = self->body;
    s32 keep = self->f24;
    b->flags = (b->flags & ~0x200) | 0x400;
    if (keep == 0) {
        b->qD0 = MakeVec4(0.0f, 3.0f, 0.0f, 0.0f);
    }
    return func_00335F9C(b);
}
