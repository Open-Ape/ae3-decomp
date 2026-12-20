#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector subtraction. */
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* The two height bounds are inferred from the comparisons after the distance test. */
struct Self {
    u8 pad0[0x200];
    v4sf low;
    u8 pad210[0x270 - 0x210];
    v4sf high;
};

extern "C" v4sf func_0037A948(void);
extern "C" f32 func_004748AC(v4sf, v4sf);

/* matching device: sign-extend the low word in one shift, as retail */
static inline f32 GetX(v4sf v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 GetY(v4sf v)
{
    return GetX((v4sf)__builtin_mips5900_prot3w((v4si)v));
}

/* matching device: the y lane is replaced by zero with pextlw, as retail */
static inline v4sf FlattenY(v4sf v)
{
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    v2di lo;
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(v));
    return (v4sf)__builtin_mips5900_pcpyld(hi, lo);
}

static inline bool Between(Self *self, f32 y)
{
    s32 inside = GetY(self->low) < y && y < GetY(self->high);
    /* matching device: keep the byte mask before converting the comparison to bool. */
    __asm__("" : "+r"(inside));
    return (u8)inside;
}

extern "C" bool func_005BD230(Self *self)
{
    v4sf from = FlattenY(self->low);
    v4sf to = FlattenY(func_0037A948());
    v4sf d = __builtin_mips5900_vsub(15, from, to, from);
    if (__builtin_sqrtf(func_004748AC(d, d)) < 20.0f) {
        f32 y = GetY(func_0037A948());
        return Between(self, y);
    }
    return false;
}
