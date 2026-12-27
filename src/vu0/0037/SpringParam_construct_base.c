#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_37ADBC;

/* matching device: pack the scalar pairs before joining them into one vector. */
static inline v4si Vec4_37ADBC(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct {
    Vec_37ADBC v0;
    Vec_37ADBC v10;
    f32 f20;
    f32 f24;
    u8 pad[0x30 - 0x28];
    v4sf v30;
    v4si v40;
    u8 b50;
} Obj_37ADBC;

/* a is an unused zeroed temporary in the original (its stack store survives at sp+0) */
void SpringParam_construct_base(Obj_37ADBC *o)
{
    /* matching device: the VU0 constant register vf0 (0, 0, 0, 1), named so that vector code can use it. */
    register v4sf vz asm("vf0");
    Vec_37ADBC a = { 0.0f, 0.0f, 0.0f, 0.0f };
    Vec_37ADBC b = { 0.0f, 0.0f, 0.0f, 0.0f };

    o->v0 = b;
    o->f24 = 0.037f;
    o->f20 = 0.9f;
    o->v30 = vz;
    o->v10 = b;
    o->v40 = Vec4_37ADBC(0.0f, 1.0f, 0.0f, 0.0f);
    o->b50 = 1;
}
