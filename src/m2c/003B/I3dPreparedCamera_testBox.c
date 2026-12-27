#include "common.h"

typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

typedef struct Obj {
    u8 pad[0x1A0];
    sceVu0FMATRIX box;
    u8 pad1E0[0x80];
    sceVu0FMATRIX view;
} Obj;

/* clip tests through the VU0 micro programs at 0x4B0 and 0x348; VI2 holds the result */
s32 I3dPreparedCamera_testBox(Obj *o, sceVu0FMATRIX m)
{
    s32 out;

    __asm__ __volatile__(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x20(%1)\n"
        "lqc2 $vf7, 0x30(%1)\n"
        "lqc2 $vf8, 0x0(%2)\n"
        "lqc2 $vf9, 0x10(%2)\n"
        "lqc2 $vf10, 0x20(%2)\n"
        "lqc2 $vf11, 0x30(%2)\n"
        "vcallms 0x4B0\n"
        "vnop\n"
        "cfc2.i %0, $vi2"
        : "=r"(out) : "r"(o->view), "r"(m));
    if (out != 0)
        return 0;
    __asm__ __volatile__(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x20(%1)\n"
        "lqc2 $vf7, 0x30(%1)\n"
        "vcallms 0x348\n"
        "vnop\n"
        "cfc2.i %0, $vi2"
        : "=r"(out) : "r"(o->box));
    return out == 0 ? 1 : 2;
}
