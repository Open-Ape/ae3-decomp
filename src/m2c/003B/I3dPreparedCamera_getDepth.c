typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));

/* z of (matrix at +0x360) * v (hand-written VU0 block) */
float I3dPreparedCamera_getDepth(char *p, sceVu0FVECTOR v)
{
    float z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0x0(%2)\n"
        "lqc2 $vf5, 0x0(%1)\n"
        "lqc2 $vf6, 0x10(%1)\n"
        "lqc2 $vf7, 0x20(%1)\n"
        "lqc2 $vf8, 0x30(%1)\n"
        "vmulax.xyzw ACC, $vf5, $vf4x\n"
        "vmadday.xyzw ACC, $vf6, $vf4y\n"
        "vmaddaz.xyzw ACC, $vf7, $vf4z\n"
        "vmaddw.xyzw $vf4, $vf8, $vf4w\n"
        "vaddz.x $vf4, $vf0, $vf4z\n"
        "qmfc2.ni $15, $vf4\n"
        "mtc1 $15, %0"
        : "=f"(z) : "r"(p + 0x360), "r"(v) : "$15", "memory");
    return z;
}
