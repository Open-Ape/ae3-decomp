typedef float v4sf __attribute__((vector_size(16)));




/* Calculates the cross product of two vectors; used for the side and up axes of a view matrix. */
void I3dVector_crossProduct(v4sf *v0, v4sf *v1, v4sf *v2)
{
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%0)\n"
        "lqc2 $vf5, 0(%1)\n"
        "vsub.w $vf6, $vf0, $vf0\n"
        "vopmula.xyz ACC, $vf4, $vf5\n"
        "vopmsub.xyz $vf6, $vf5, $vf4\n"
        : : "r"(v1), "r"(v2) : "memory");
    __asm__ __volatile__("sqc2 $vf6, 0(%0)" : : "r"(v0) : "memory");
}
