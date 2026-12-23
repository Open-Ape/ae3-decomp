#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* the game's Vec4(x, y, z, w) (xy pair first, zw kept as u128, as func_003900B8) */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

void func_00378E4C(void *);
void func_00379EF8(void *, u128, s32);

typedef struct {
    u8 pad[0x210];
    u8 a[0x70];
    u8 b[0x70];
    u8 c[0x94];
    u8 d[1];
} BreathEntity;

void BreathEntity_draw(BreathEntity *self)
{
    u128 v;
    func_00378E4C(self->d);
    v = MakeVec4(1.0f, 1.0f, 0.0f, 1.0f);
    func_00379EF8(self->a, v, 0);
    func_00379EF8(self->b, v, 0);
    func_00379EF8(self->c, v, 0);
}
