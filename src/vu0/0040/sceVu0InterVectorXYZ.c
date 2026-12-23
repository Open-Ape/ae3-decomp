typedef float v4sf __attribute__((vector_size(16)));

void sceVu0InterVectorXYZ(v4sf *dst, v4sf *a, v4sf *b, float t)
{
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%0)\n"
        "lqc2 $vf5, 0(%1)\n"
        "mfc1 $8, %2\n"
        "qmtc2 $8, $vf6\n"
        "vmove.w $vf9, $vf4\n"
        "vaddw.x $vf7, $vf0, $vf0w\n"
        "vsub.x $vf8, $vf7, $vf6\n"
        "vmulax.xyz ACC, $vf4, $vf6x\n"
        "vmaddx.xyz $vf9, $vf5, $vf8x\n"
        : : "r"(a), "r"(b), "f"(t) : "$8", "memory");
    __asm__ __volatile__("sqc2 $vf9, 0(%0)" : : "r"(dst) : "memory");
}
