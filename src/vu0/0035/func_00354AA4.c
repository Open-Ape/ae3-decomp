#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

static inline v4sf Normalize(v4sf v)
{
    v4sf l;
    l = __builtin_mips5900_vmul(15, v, v, l);
    l = __builtin_mips5900_vaddbc(11, l, l, 2, l);
    l = __builtin_mips5900_vaddbc(15, l, l, 4, l);
    return __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, l, 1)), v);
}

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline v4si SetY(v4si v, f32 y)
{
    v4si low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4si)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

typedef struct { u8 pad[0x10]; v4si r1, r2, r3; v4sf pos; } Obj;
typedef struct { v4si r0, r1, r2; v4sf pos; } Out;

void func_00354AA4(Obj **pp, Out *o) {
    Obj *p = *pp;
    register v4sf off asm("vf3") = (v4sf)Vec4(0.0f, 0.8f, 0.0f, 0.0f); /* matching device: register pin */
    register v4sf r asm("vf2"); /* matching device: register pin */
    o->r0 = p->r1;
    o->r1 = p->r2;
    o->r2 = p->r3;
    register v4sf pos asm("vf1") = p->pos; /* matching device: register pin */
    /* matching device: the add as an asm with pinned operands (sum vf2, position vf1, offset vf3) */
    __asm__("vadd.xyzw %0,%1,%2" : "=j"(r) : "j"(pos), "j"(off));
    o->pos = r;
}
