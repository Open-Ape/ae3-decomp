/* matching device: -Os -G0 -fno-cse-skip-blocks -mvu0-use-vf1-vf31 for the instruction schedule. */
#include "common.h"
#include "m2c_ee_packed.h"
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: read the low vector word without conversion. */
static inline f32 ee_low(s128 a)
{
    f32 t;
    __asm__("sll %0,%1,0" : "=r"(t) : "r"(a));
    return t;
}

/* matching device: insert the low scalar word in Y. */
static inline s128 ee_pextlw(f32 y, s128 v)
{
    s128 r;
    __asm__("pextlw %0,%1,%2" : "=r"(r) : "r"(y), "r"(v));
    return r;
}

/* matching device: vf0 supplies one in W for the reciprocal square root. */
register v4sf ee_zero asm("vf0");
typedef long long v2di __attribute__((vector_size(16)));

s128 limitFlatLength(s128 vec, f32 limit)
{
    /* matching device: insert zero from t7 into the low pair in t6. */
    register s32 zero asm("t7") = 0;
    register v2di lo asm("t6");
    /* matching device: pack X and the new Y before appending Z and W. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(zero), "r"(vec));
    v2di hi = __builtin_mips5900_pcpyud((v2di)vec, (v2di)vec);
    v2di flat = __builtin_mips5900_pcpyld(hi, (v2di)lo);
    v4sf p = (v4sf)flat;
    /* matching device: accumulate the horizontal squared length in vf2. */
    register v4sf d asm("vf2") = __builtin_mips5900_vmul(15, p, p, p);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    int shorter;
    s128 result = vec;
    shorter = __builtin_sqrtf(ee_low((s128)d)) < limit;
    if (!(u8)shorter) {
        f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(ee_zero, 8, d, 1));
        s128 y = m2c_ee_prot3w(vec);
        v4sf x = (v4sf)flat;
        /* Normalize the horizontal vector before applying the limit. */
        v4sf n = __builtin_mips5900_vmulf(15, x, q, x);
        /* Only the X lane of the promoted limit is used. */
        v4sf r = __builtin_mips5900_vpromotef(limit);
        r = __builtin_mips5900_vmulbc(15, n, r, 1, r);
        /* Restore the original Y component after scaling in the XZ plane. */
        s128 held = (s128)r;
        result = m2c_ee_pcpyld(m2c_ee_pcpyud(held, held), ee_pextlw(ee_low(y), held));
    }
    return result;
}
