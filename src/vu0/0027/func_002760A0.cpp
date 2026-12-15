#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Mat276 {
    u128 r[4];
};

struct Owner276 {
    u8 pad[0x50];
    Mat276 m;
};

struct Obj276 {
    u8 pad[0x1C];
    Owner276 *owner;
    u8 pad20[0x10];
    v4sf pos;
};

extern "C" Mat276 *func_002760A0(Obj276 *self, Mat276 *out)
{
    if (Eq128((v4si)self->pos, (v4si)vz)) {
        *out = self->owner->m;
    } else {
        Owner276 *o = self->owner;
        v4sf v, t;
        v4sf r0 = (v4sf)o->m.r[0];
        out->r[0] = (u128)r0;
        v4sf r1 = (v4sf)o->m.r[1];
        out->r[1] = (u128)r1;
        v4sf r2 = (v4sf)o->m.r[2];
        out->r[2] = (u128)r2;
        v4sf r3 = (v4sf)o->m.r[3];
        out->r[3] = (u128)r3;
        v = __builtin_mips5900_vsub(15, vz, vz, v);
        v = __builtin_mips5900_vsub(15, v, self->pos, v);
        t = __builtin_mips5900_vmulbc(15, r0, v, 1, t);
        t = __builtin_mips5900_vmaddbc(15, t, r1, v, 2, t);
        t = __builtin_mips5900_vmaddbc(15, t, r2, v, 4, t);
        t = __builtin_mips5900_vmaddbc(15, t, r3, vz, 8, t);
        out->r[3] = (u128)t;
    }
    return out;
}
