typedef float Vector[4] __attribute__((aligned(16)));
extern int i3d_testBoxSphereAlongLine(const Vector, const Vector, const Vector);

/* The fourth component of start supplies the radius around the box. */
int i3d_testBoxSphereAlongRay(const Vector start, const Vector direction, const Vector extent)
{
    Vector gap, product;
    register float radius asm("$f1") = start[3];
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "vabs.xyzw $vf5, $vf4\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(gap), "r"(start), "f"(radius) : "memory");
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "vsub.xyzw $vf6, $vf4, $vf5\n\t"
        "sqc2 $vf6, 0(%0)"
        : : "r"(gap), "r"(extent) : "memory");
    __asm__ volatile(
        "lqc2 $vf1, 0(%1)\n\t"
        "lqc2 $vf2, 0(%2)\n\t"
        "vmul.xyzw $vf3, $vf1, $vf2\n\t"
        "sqc2 $vf3, 0(%0)"
        : : "r"(product), "r"(start), "r"(direction) : "memory");
    float gx = gap[0];
    register float gy asm("$f3") = gap[1];
    float gz = gap[2];
    float px = product[0];
    float py = product[1];
    float pz = product[2];
    if ((gx > radius && px >= 0) ||
        (gy > radius && py >= 0) ||
        (gz > radius && pz >= 0)) return 0;
    return i3d_testBoxSphereAlongLine(start, direction, extent);
}
