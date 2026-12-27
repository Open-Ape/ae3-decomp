typedef float v4sf __attribute__((vector_size(16)));




/* Limits all four parts of a vector to a smallest and a largest value. No caller in the game. */
void I3dVector_clamp(v4sf *dst, v4sf *src, float lo, float hi)
{
    __asm__ __volatile__(
        "mfc1 $8, %1\n"
        "mfc1 $9, %2\n"
        "lqc2 $vf6, 0(%0)\n"
        "qmtc2 $8, $vf4\n"
        "qmtc2 $9, $vf5\n"
        "vmaxx.xyzw $vf6, $vf6, $vf4x\n"
        "vminix.xyzw $vf6, $vf6, $vf5x\n"
        : : "r"(src), "f"(lo), "f"(hi) : "$8", "$9", "memory");
    __asm__ __volatile__("sqc2 $vf6, 0(%0)" : : "r"(dst) : "memory");
}
