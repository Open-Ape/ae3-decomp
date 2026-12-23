#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: ppacw asm helper, the game's Vec4(x, y, z, w) as in src/m2c/no_sibcall/BreathEntity_draw.c */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

void func_00379EF8(void *, u128, s32);

typedef struct {
    u8 pad[0x200];
    u8 a[0x70];
    u8 b[1];
} BarEntity;

void BarEntity_draw(BarEntity *self)
{
    u128 v;
    v = MakeVec4(1.0f, 0.0f, 0.0f, 1.0f);
    func_00379EF8(self->a, v, 0);
    func_00379EF8(self->b, v, 0);
}
