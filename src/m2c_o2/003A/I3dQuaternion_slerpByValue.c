#include "common.h"

f32 acosf(f32);
f32 sinf(f32);

/* matching device: VU0 quaternion dot product. The inputs stay in vf4 and vf5 for the blend below. */
static inline f32 dot(u128 a, u128 b)
{
    f32 d;
    __asm__ volatile(
        "qmtc2.ni %1,$vf4\n\tqmtc2.ni %2,$vf5\n\tvmul.xyzw $vf6,$vf4,$vf5\n\t"
        "vaddy.x $vf6,$vf6,$vf6y\n\tvaddz.x $vf6,$vf6,$vf6z\n\tvaddw.x $vf6,$vf6,$vf6w\n\t"
        "qmfc2.ni $2,$vf6\n\tmtc1 $2,%0"
        : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
    return d;
}

/* Quaternion slerp along the shorter arc: the by-value form of I3dQuaternion_slerp. */
u128 I3dQuaternion_slerpByValue(u128 a, u128 b, f32 t)
{
    u128 out;
    f32 d = dot(a, b);
    if (d < 0.0f) {
        d = -d;
        /* matching device: reverse the first quaternion in the VU register */
        __asm__ volatile("vsubw.x $vf6,$vf0,$vf0w\n\tvmulx.xyzw $vf4,$vf4,$vf6x");
    }
    if (d < 0.9f) {
        f32 theta = acosf(d);
        f32 inv = 1.0f / sinf(theta);
        f32 left = sinf(theta * t);
        f32 right = sinf(theta * (1.0f - t));
        /* matching device: weighted quaternion sum on VU0 */
        __asm__ volatile(
            "mfc1 $8,%0\n\tqmtc2.ni $8,$vf6\n\tmfc1 $8,%1\n\tqmtc2.ni $8,$vf7\n\t"
            "mfc1 $8,%2\n\tqmtc2.ni $8,$vf8\n\tvmulax.xyzw ACC,$vf4,$vf6x\n\t"
            "vmaddx.xyzw $vf4,$vf5,$vf7x\n\tvmulx.xyzw $vf4,$vf4,$vf8x"
            : : "f"(left), "f"(right), "f"(inv) : "$8");
    } else {
        /* matching device: linear interpolation and VU0 normalization */
        __asm__ volatile(
            "mfc1 $8,%0\n\tqmtc2.ni $8,$vf6\n\tvaddw.x $vf2,$vf0,$vf0w\n\t"
            "vsub.x $vf2,$vf2,$vf6\n\tvmulax.xyzw ACC,$vf4,$vf6x\n\t"
            "vmaddx.xyzw $vf4,$vf5,$vf2x\n\tvmul.xyzw $vf5,$vf4,$vf4\n\t"
            "vaddy.x $vf5,$vf5,$vf5y\n\tvaddz.x $vf5,$vf5,$vf5z\n\t"
            "vaddw.x $vf5,$vf5,$vf5w\n\tvrsqrt Q,$vf0w,$vf5x\n\tvwaitq\n\tvmulq.xyzw $vf4,$vf4,Q"
            : : "f"(t) : "$8");
    }
    /* matching device: return the VU result */
    __asm__ volatile("qmfc2.ni %0,$vf4" : "=r"(out));
    return out;
}
