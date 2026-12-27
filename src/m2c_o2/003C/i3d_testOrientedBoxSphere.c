#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));

/* matching device: keep the three dot products in the VU accumulator and return
   the excess and its component-wise square together. */
static inline void Project(Vector d, Vector sq, const Vector p, const Vector extent, const Vector *matrix)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%2)\n\t"
        "lqc2 $vf3, 0(%3)\n\t"
        "lqc2 $vf5, 0(%4)\n\t"
        "lqc2 $vf6, 16(%4)\n\t"
        "lqc2 $vf7, 32(%4)\n\t"
        "lqc2 $vf8, 48(%4)\n\t"
        "vsub.xyzw $vf1, $vf4, $vf8\n\t"
        "vmul.xyzw $vf10, $vf1, $vf5\n\t"
        "vmul.xyzw $vf11, $vf1, $vf6\n\t"
        "vmul.xyzw $vf12, $vf1, $vf7\n\t"
        "vaddy.x $vf10, $vf10, $vf10y\n\t"
        "vaddx.y $vf11, $vf11, $vf11x\n\t"
        "vaddx.z $vf12, $vf12, $vf12x\n\t"
        "vaddaz.x ACC, $vf10, $vf10z\n\t"
        "vaddaz.y ACC, $vf11, $vf11z\n\t"
        "vadday.z ACC, $vf12, $vf12y\n\t"
        "vaddax.w ACC, $vf4, $vf0x\n\t"
        "vmaddx.xyzw $vf2, $vf0, $vf0x\n\t"
        "vabs.xyzw $vf2, $vf2\n\t"
        "vsub.xyzw $vf2, $vf2, $vf3\n\t"
        "vmul.xyzw $vf3, $vf2, $vf2\n\t"
        "sqc2 $vf2, 0(%0)\n\t"
        "sqc2 $vf3, 0(%1)"
        : : "r"(d), "r"(sq), "r"(p), "r"(extent), "r"(matrix) : "memory");
}

/* Tells whether a sphere touches a turned box, given by half sizes and matrix. */
s32 i3d_testOrientedBoxSphere(const Vector p, const Vector extent, const Vector *matrix)
{
    Vector d, sq;
    Project(d, sq, p, extent, matrix);
    if (d[0] <= 0.0f) {
        if (d[1] <= 0.0f) {
            if (d[2] <= 0.0f)
                return 1;
            return d[2] <= d[3];
        }
        if (d[2] <= 0.0f)
            return d[1] <= d[3];
        return sq[1] + sq[2] <= sq[3];
    }
    if (d[1] <= 0.0f) {
        if (d[2] <= 0.0f)
            return d[0] <= d[3];
        return sq[0] + sq[2] <= sq[3];
    }
    if (d[2] <= 0.0f)
        return sq[0] + sq[1] <= sq[3];
    return sq[0] + sq[1] + sq[2] <= sq[3];
}
