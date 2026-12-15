#include "common.h"

/* Clears the two floats at the start and flattens the scale vector: scale *= v with y cleared, then y cleared again;
 * the result also goes to the two vectors after it. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

static inline v4si SetY(v4si v, f32 y)
{
    v4si low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4si)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

typedef struct {
    f32 f0;
    f32 f4;
    u8 pad8[8];
    v4si f10;
    v4si f20;
    v4si f30;
} Obj;

void func_00331BC4(Obj *o, v4si v)
{
    v4sf m;
    v4si r;
    f32 z = 0.0f;
    o->f0 = z;
    o->f4 = z;
    m = __builtin_mips5900_vmul(15, (v4sf)o->f10, (v4sf)SetY(v, z), m);
    r = SetY((v4si)m, z);
    o->f10 = r;
    o->f30 = r;
    o->f20 = r;
}
