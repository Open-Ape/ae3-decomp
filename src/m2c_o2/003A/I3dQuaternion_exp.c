#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
f32 I3dVector_dotProduct(const Vector, const Vector);
f32 sinf(f32);
f32 cosf(f32);

/* matching device: wait for the scalar result before the EE square root. */
static inline f32 Root(f32 x)
{
    f32 y;
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(y) : "f"(x));
    return y;
}

/* Calculates the exponential of a quaternion without w: turns axis times half angle back into a rotation. Reverse of
 * the logarithm. */
void I3dQuaternion_exp(Vector out, const Vector in)
{
    /* matching device: preserve the scalar s2 save slot in the library frame. */
    register s32 scratch asm("s2");
    f32 angle = Root(I3dVector_dotProduct(in, in));

    __asm__ volatile("" : "=r"(scratch));
    if (angle > 0.0f) {
        f32 scale = sinf(angle) / angle;
        /* matching device: the library scales xyz with vf4 and vf5. */
        __asm__ volatile(
            "lqc2 $vf4, 0(%1)\n\t"
            "mfc1 $8, %2\n\t"
            "qmtc2 $8, $vf5\n\t"
            "vmulx.xyz $vf4, $vf4, $vf5x\n\t"
            "sqc2 $vf4, 0(%0)"
            : : "r"(out), "r"(in), "f"(scale) : "$8", "memory");
        out[3] = cosf(angle);
    } else {
        /* matching device: store the identity quaternion from vf0. */
        __asm__ volatile("sqc2 $vf0, 0(%0)" : : "r"(out) : "memory");
    }
}
