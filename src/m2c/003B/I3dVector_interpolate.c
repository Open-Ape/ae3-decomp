typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));




/* Mixes two vectors or quaternions; the number is the share of the first one. Used between keys of a motion. */
/* libvu0 sceVu0InterVector: v0 = v1 * r + v2 * (1 - r) */
void I3dVector_interpolate(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2, float r)
{
    __asm__ __volatile__(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "mfc1 $8, %3\n"
        "qmtc2 $8, $vf6\n"
        "vmove.w $vf9, $vf4\n"
        "vaddw.x $vf7, $vf0, $vf0w\n"
        "vsub.x $vf8, $vf7, $vf6\n"
        "vmulax.xyzw ACC, $vf4, $vf6\n"
        "vmaddx.xyzw $vf9, $vf5, $vf8\n"
        "sqc2 $vf9, 0x0(%0)"
        : : "r"(v0), "r"(v1), "r"(v2), "f"(r) : "$8", "memory");
}
