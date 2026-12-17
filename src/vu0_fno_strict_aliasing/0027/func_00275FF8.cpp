/* matching device: -Os -G0 -mvu0-use-vf1-vf31 -fno-strict-aliasing keeps the four VU matrix loads in order. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* matching device: the EE constant vector occupies vf0. */
register v4sf vz asm("vf0");

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    /* matching device: reduce the packed equality mask. */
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

extern "C" {
extern s8 D_0073F860;
extern Mat276 D_0073F870;
}

extern "C" Mat276 *func_00275FF8(Obj276 *self)
{
    if (Eq128((v4si)self->pos, (v4si)vz)) {
        return &self->owner->m;
    }

    if (!D_0073F860) {
        D_0073F870 = self->owner->m;
        D_0073F860 = 1;
    }

    /* matching device: VU intrinsics retain the multiply-accumulate sequence. */
    v4sf v, t;
    v = __builtin_mips5900_vsub(15, vz, vz, v);
    v = __builtin_mips5900_vsub(15, v, self->pos, v);
    t = __builtin_mips5900_vmulbc(15, (v4sf)D_0073F870.r[0], v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)D_0073F870.r[1], v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)D_0073F870.r[2], v, 4, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)D_0073F870.r[3], vz, 8, t);
    D_0073F870.r[3] = (u128)t;
    return &D_0073F870;
}
