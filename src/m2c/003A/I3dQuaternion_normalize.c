typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));

/* v0 = v1 / |v1| over all four lanes (vrsqrt form, hand-written VU0 block) */
void I3dQuaternion_normalize(sceVu0FVECTOR v0, sceVu0FVECTOR v1)
{
    __asm__ __volatile__(
        "lqc2 $vf4, 0x0(%1)\n"
        "vmul.xyzw $vf5, $vf4, $vf4\n"
        "vaddy.x $vf5, $vf5, $vf5\n"
        "vaddz.x $vf5, $vf5, $vf5\n"
        "vaddw.x $vf5, $vf5, $vf5\n"
        "vrsqrt Q, $vf0w, $vf5x\n"
        "vwaitq\n"
        "vmulq.xyzw $vf6, $vf4, Q"
        : : "r"(v0), "r"(v1) : "memory");
    __asm__ __volatile__("sqc2    $vf6,0x0(%0)" : : "r"(v0) : "memory");
}
