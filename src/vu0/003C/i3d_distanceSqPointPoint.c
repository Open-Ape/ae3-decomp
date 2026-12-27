typedef float v4sf __attribute__((vector_size(16)));

/* Returns the squared distance between two points. */
float i3d_distanceSqPointPoint(v4sf *a, v4sf *b)
{
    float r;
    __asm__ __volatile__(
        "lqc2 $vf3, 0(%1)\n"
        "lqc2 $vf4, 0(%2)\n"
        "vsub.xyzw $vf4, $vf3, $vf4\n"
        "vmul.xyzw $vf4, $vf4, $vf4\n"
        "vaddy.x $vf4, $vf4, $vf4y\n"
        "vaddz.x $vf4, $vf4, $vf4z\n"
        "qmfc2 %0, $vf4\n"
        : "=r"(r) : "r"(a), "r"(b));
    return r;
}
