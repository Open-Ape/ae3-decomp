#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack each pair of float bit patterns into the two low lanes. */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}
typedef struct { u128 a, b; } Pair;
typedef struct {
    u8 pad[0x60];
    v4si f60;
    v4si f70;
    v4si f80;
    v4si f90;
    v4si fA0;
    v4si fB0;
    Pair fC0;
    u8 fE0, fE1, fE2, fE3;
    s32 fE4;
} Obj;

void func_0038A658(Obj *o)
{
    /* matching device: the repeated initialization fixes the order of the vector stores. */
    o->f90 = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    o->fE1 = 0;
    o->f60 = Vec4(1.0f, 1.0f, 1.0f, 1.0f);
    o->f90 = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    {
        Pair z;
        z.a = 0;
        z.b = 0;
        o->fC0.b = z.b;
        o->fC0.a = z.a;
    }
    o->fE2 = 0;
    o->fE3 = 0;
    /* matching device: keep this store after the final byte clear. */
    *(volatile v4si *)&o->fA0 = Vec4(1.0f, 1.0f, 1.0f, 1.0f);
    o->fB0 = Vec4(1.0f, 1.0f, 1.0f, 1.0f);
    o->fE4 = 0;
    o->f70 = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    o->fE0 = 0;
}
