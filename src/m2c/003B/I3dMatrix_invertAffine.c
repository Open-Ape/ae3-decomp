typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));




/* libvu0 sceVu0InversMatrix: m0 = inverse of the affine matrix m1 */
void I3dMatrix_invertAffine(sceVu0FMATRIX m0, sceVu0FMATRIX m1)
{
    __asm__ __volatile__(
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x10(%1)\n"
        "lqc2 $vf3, 0x20(%1)\n"
        "lqc2 $vf4, 0x30(%1)\n"
        "vopmula.xyz ACC, $vf1, $vf2\n"
        "vopmsub.xyz $vf7, $vf2, $vf1\n"
        "vaddw.xyz $vf11, $vf0, $vf0w\n"
        "vopmula.xyz ACC, $vf2, $vf3\n"
        "vopmsub.xyz $vf5, $vf3, $vf2\n"
        "vmul.xyzw $vf8, $vf7, $vf3\n"
        "vopmula.xyz ACC, $vf3, $vf1\n"
        "vopmsub.xyz $vf6, $vf1, $vf3\n"
        "vsub.xyz $vf4, $vf0, $vf4\n"
        "vadday.x ACC, $vf8, $vf8y\n"
        "vmaddz.x $vf8, $vf11, $vf8z\n"
        "vdiv Q, $vf0w, $vf8x\n"
        "vmove.w $vf4, $vf0\n"
        "vwaitq\n"
        "vaddq.xyz $vf10, $vf0, Q\n"
        "vsub.w $vf1, $vf0, $vf0\n"
        "vsub.w $vf2, $vf0, $vf0\n"
        "vsub.w $vf3, $vf0, $vf0\n"
        "vmulx.x $vf1, $vf10, $vf5x\n"
        "vmuly.x $vf2, $vf10, $vf5y\n"
        "vmulz.x $vf3, $vf10, $vf5z\n"
        "vmulx.y $vf1, $vf10, $vf6x\n"
        "vmuly.y $vf2, $vf10, $vf6y\n"
        "vmulz.y $vf3, $vf10, $vf6z\n"
        "vmulx.z $vf1, $vf10, $vf7x\n"
        "vmuly.z $vf2, $vf10, $vf7y\n"
        "vmulz.z $vf3, $vf10, $vf7z\n"
        "vmulax.xyz ACC, $vf1, $vf4x\n"
        "vmadday.xyz ACC, $vf2, $vf4y\n"
        "vmaddz.xyz $vf4, $vf3, $vf4z\n"
        "sqc2 $vf1, 0x0(%0)\n"
        "sqc2 $vf2, 0x10(%0)\n"
        "sqc2 $vf3, 0x20(%0)"
        : : "r"(m0), "r"(m1) : "memory");
    __asm__ __volatile__("sqc2    $vf4,0x30(%0)" : : "r"(m0) : "memory");
}
