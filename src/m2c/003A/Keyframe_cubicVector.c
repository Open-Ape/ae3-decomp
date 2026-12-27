#include "common.h"

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

extern sceVu0FMATRIX D_007201F0;

/* point on a cubic segment: the basis matrix times (t^3, t^2, t, 1), then the four control points */
void Keyframe_cubicVector(sceVu0FVECTOR out, sceVu0FVECTOR p1, sceVu0FVECTOR p0, sceVu0FVECTOR p3, sceVu0FVECTOR p2, f32 t)
{
    sceVu0FVECTOR v;
    f32 t2 = t * t;

    v[2] = t;
    v[1] = t2;
    v[0] = t2 * t;
    __asm__ __volatile__(
        "lqc2 $vf8, 0x0(%1)\n"
        "lqc2 $vf4, 0x0(%2)\n"
        "lqc2 $vf5, 0x10(%2)\n"
        "lqc2 $vf6, 0x20(%2)\n"
        "lqc2 $vf7, 0x30(%2)\n"
        "vmulax.xyzw ACC, $vf4, $vf8x\n"
        "vmadday.xyzw ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf9, $vf7, $vf0w\n"
        "lqc2 $vf4, 0x0(%3)\n"
        "lqc2 $vf5, 0x0(%4)\n"
        "lqc2 $vf6, 0x0(%5)\n"
        "lqc2 $vf7, 0x0(%6)\n"
        "vmulax.xyzw ACC, $vf4, $vf9x\n"
        "vmadday.xyzw ACC, $vf5, $vf9y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf9z\n"
        "vmaddw.xyzw $vf10, $vf7, $vf9w\n"
        "sqc2 $vf10, 0x0(%0)"
        : : "r"(out), "r"(v), "r"(D_007201F0), "r"(p0), "r"(p1), "r"(p2), "r"(p3) : "memory");
}
