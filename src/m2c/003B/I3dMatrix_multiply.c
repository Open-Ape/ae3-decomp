typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));




/* libvu0-style matrix multiply through the VU0 micro program at address 0 */
void I3dMatrix_multiply(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2)
{
    __asm__ __volatile__(
        "lqc2 $vf4, 0x0(%1)\n"
        "pref 0, 0x0(%2)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x20(%1)\n"
        "lqc2 $vf7, 0x30(%1)\n"
        "lqc2 $vf8, 0x0(%2)\n"
        "lqc2 $vf9, 0x10(%2)\n"
        "lqc2 $vf10, 0x20(%2)\n"
        "lqc2 $vf11, 0x30(%2)\n"
        "vcallms 0x0\n"
        "pref 0, 0x0(%0)\n"
        "qmfc2.i $2, $vf3\n"
        "sqc2 $vf8, 0x0(%0)\n"
        "sqc2 $vf9, 0x10(%0)\n"
        "sqc2 $vf10, 0x20(%0)\n"
        "sqc2 $vf11, 0x30(%0)\n"
        "nop"
        : : "r"(m0), "r"(m1), "r"(m2) : "$2", "memory");
}
