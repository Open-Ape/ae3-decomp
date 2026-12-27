#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
f32 acosf(f32);
f32 sinf(f32);


/* Calculates the logarithm of a unit quaternion: its axis times half the angle in radians; no rotation gives zeros. */
void I3dQuaternion_log(Vector out, const Vector in)
{
    /* matching device: preserve the library vector argument registers. */
    register f32 *dst asm("s0") = out;
    register const f32 *src asm("s1") = in;
    f32 angle = acosf(in[3]);
    f32 sine = sinf(angle);
    if (sine > 0.0f) {
        f32 scale = angle / sine;
        /* matching device: the library scales xyz with vf4 and vf5. */
        __asm__ volatile(
            "lqc2 $vf4, 0(%1)\n\t"
            "mfc1 $8, %2\n\t"
            "qmtc2 $8, $vf5\n\t"
            "vmulx.xyz $vf4, $vf4, $vf5x\n\t"
            "sqc2 $vf4, 0(%0)"
            : : "r"(dst), "r"(src), "f"(scale) : "$8", "memory");
        dst[3] = 0.0f;
    } else {
        /* matching device: the zero quaternion is one EE quadword store. */
        __asm__ volatile("sq $0,0(%0)" : : "r"(dst) : "memory");
    }
}
