#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: the game's Vec4(x, y, z, w) through ppacw */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    v4si zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

typedef struct {
    u8 pad0[0x94];
    s32 f94;
    s32 f98;
    u8 pad9C[4];
    v4sf fA0;
    u8 padB0[0xA4];
    f32 f154;
    u8 pad158[4];
    f32 f15C;
} Obj;

void func_00285774(s32, v4sf, f32, s32, s32);

void func_004D4224(Obj *p, s32 a, s32 b)
{
    v4sf v;
    f32 zero = 0.0f;
    f32 t = p->f154;

    if (p->f94 > 0) {
        return;
    }
    if (p->f98 > 0) {
        return;
    }
    if (t > zero) {
        return;
    }
    v = __builtin_mips5900_vadd(15, p->fA0, (v4sf)MakeVec4(zero, 2.0f, zero, zero), v);
    func_00285774(1, v, p->f15C, a, b);
}
