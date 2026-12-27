typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));




/* Multiplies a vector by a matrix, for example to bring a point into another coordinate system. */
/* libvu0 sceVu0ApplyMatrix: v0 = m0 * v1 */
void I3dMatrix_transformVector(sceVu0FVECTOR v0, sceVu0FMATRIX m0, sceVu0FVECTOR v1)
{
    __asm__ __volatile__(
        "lqc2 $vf8, 0x0(%2)\n"
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x20(%1)\n"
        "lqc2 $vf7, 0x30(%1)\n"
        "vmulax.xyzw ACC, $vf4, $vf8\n"
        "vmadday.xyzw ACC, $vf5, $vf8\n"
        "vmaddaz.xyzw ACC, $vf6, $vf8\n"
        "vmaddw.xyzw $vf9, $vf7, $vf8"
        : : "r"(v0), "r"(m0), "r"(v1) : "memory");
    __asm__ __volatile__("sqc2    $vf9,0x0(%0)" : : "r"(v0) : "memory");
}
