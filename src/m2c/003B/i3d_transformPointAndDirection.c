typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

/* out[0].xyz = m * (v[0].xyz, 1), out[1].xyz = m * (v[1].xyz, 0) (hand-written VU0 block) */
void i3d_transformPointAndDirection(sceVu0FVECTOR *out, sceVu0FMATRIX m, sceVu0FVECTOR *v)
{
    __asm__ __volatile__(
        "lqc2 $vf3, 0x0(%2)\n"
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x20(%1)\n"
        "lqc2 $vf7, 0x30(%1)\n"
        "lqc2 $vf8, 0x10(%2)\n"
        "vmulax.xyz ACC, $vf4, $vf3x\n"
        "vmadday.xyz ACC, $vf5, $vf3y\n"
        "vmaddaz.xyz ACC, $vf6, $vf3z\n"
        "vmaddw.xyz $vf3, $vf7, $vf0w\n"
        "vmulax.xyz ACC, $vf4, $vf8x\n"
        "vmadday.xyz ACC, $vf5, $vf8y\n"
        "vmaddz.xyz $vf8, $vf6, $vf8z\n"
        "sqc2 $vf3, 0x0(%0)"
        : : "r"(out), "r"(m), "r"(v) : "memory");
    __asm__ __volatile__("sqc2    $vf8,0x10(%0)" : : "r"(out) : "memory");
}
