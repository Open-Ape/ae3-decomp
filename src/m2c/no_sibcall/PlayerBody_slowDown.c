#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* the game's Vec4(x, y, z, w) (xy pair first, zw kept as u128, as wipe_drawPicture) */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

void VectorTween_scale(void *, u128);

typedef struct {
    u8 pad[0x200];
    u8 member[1];
} Object;

void PlayerBody_slowDown(Object *self, f32 x)
{
    VectorTween_scale(self->member, MakeVec4(x, 1.0f, x, 0.0f));
}
