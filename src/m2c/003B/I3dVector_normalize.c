typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));




/* libvu0 sceVu0Normalize (vrsqrt form): v0.xyz = v1.xyz / |v1.xyz|, v0.w = 0 */
void I3dVector_normalize(sceVu0FVECTOR v0, sceVu0FVECTOR v1)
{
    __asm__ __volatile__(
        "lqc2 $vf4, 0x0(%1)\n"
        "vmul.xyz $vf5, $vf4, $vf4\n"
        "vaddy.x $vf5, $vf5, $vf5\n"
        "vaddz.x $vf5, $vf5, $vf5\n"
        "vrsqrt Q, $vf0w, $vf5x\n"
        "vsub.w $vf6, $vf0, $vf0\n"
        "vwaitq\n"
        "vmulq.xyz $vf6, $vf4, Q"
        : : "r"(v0), "r"(v1) : "memory");
    __asm__ __volatile__("sqc2    $vf6,0x0(%0)" : : "r"(v0) : "memory");
}
