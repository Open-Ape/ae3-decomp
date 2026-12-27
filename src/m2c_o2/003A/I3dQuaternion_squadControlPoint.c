#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void I3dQuaternion_multiply(Vector, const Vector, const Vector);
void I3dQuaternion_log(Vector, const Vector);
void I3dVector_add(Vector, const Vector, const Vector);
void I3dVector_scale(Vector, const Vector, f32);
void I3dQuaternion_exp(Vector, const Vector);

/* Calculates the control rotation for smooth interpolation at a key from the rotations of the key before and the key
 * behind it. No caller. */
void I3dQuaternion_squadControlPoint(Vector out, const Vector a, const Vector q, const Vector b)
{
    Vector t, left, right, conjugate;
    f32 scale = -1.0f;
    /* matching device: the library scales xyz with vf4 and vf5. */
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "mfc1 $8, %2\n\t"
        "qmtc2 $8, $vf5\n\t"
        "vmulx.xyz $vf4, $vf4, $vf5x\n\t"
        "sqc2 $vf4, 0(%0)"
        : : "r"(conjugate), "r"(q), "f"(scale) : "$8", "memory");
    conjugate[3] = q[3];
    I3dQuaternion_multiply(t, conjugate, a);
    I3dQuaternion_log(left, t);
    I3dQuaternion_multiply(t, conjugate, b);
    I3dQuaternion_log(right, t);
    I3dVector_add(t, right, left);
    I3dVector_scale(t, t, -0.25f);
    I3dQuaternion_exp(t, t);
    I3dQuaternion_multiply(out, q, t);
}
