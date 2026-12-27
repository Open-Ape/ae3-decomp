typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));

/* Turns the sign of all four parts of a vector; the camera setup uses it for the viewing direction. */
/* libvu0 sceVu0Negate-style: v0 = 0 - v1 */
void vu0_negateVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1)
{
    __asm__ __volatile__(
        "lqc2 $vf4, 0x0(%1)\n"
        "vsub.xyzw $vf5, $vf0, $vf0\n"
        "vsub.xyzw $vf6, $vf5, $vf4"
        : : "r"(v0), "r"(v1) : "memory");
    __asm__ __volatile__("sqc2    $vf6,0x0(%0)" : : "r"(v0) : "memory");
}
