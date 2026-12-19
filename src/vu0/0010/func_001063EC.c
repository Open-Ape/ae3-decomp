#include "common.h"

typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: use the VU constant vector. */
register v4sf vz asm("vf0");

/* Replace one component of a packed vector with a 32-bit value. */
static inline u128 set_lane(u128 v, s32 i, s32 value)
{
    v2di mask, bits;
    s32 sh = 16 - i * 4;

    mask = (v2di)(u128)0xFFFFFFFF;
    /* matching device: only the low 32 bits of the value are defined. */
    asm("pand %0,%1,%2" : "=&r"(bits) : "r"(value), "r"(mask));
    /* matching device: rotate value and mask into lane i */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(bits), "+r"(mask) : "r"(sh));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)v, mask), bits);
}

typedef struct { u128 *p; s32 i; } Ref;

/* Unit vector from one point to another in the horizontal plane (Y cleared). */
u128 func_001063EC(u128 from, u128 to)
{
    u128 d = (u128)__builtin_mips5900_vsub(15, (v4sf)to, (v4sf)from, (v4sf)from);
    /* matching device: form the vector address in t7. */
    register u128 *pd asm("t7") = &d;
    Ref r = { pd, 1 };
    u128 nd = set_lane(d, r.i, 0);
    *r.p = nd;
    {
        v4sf v = (v4sf)nd;
        v4sf sq = __builtin_mips5900_vmul(15, v, v, v);
        sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
        sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, sq, 1));
        return (u128)__builtin_mips5900_vmulf(15, v, inv, v);
    }
}
