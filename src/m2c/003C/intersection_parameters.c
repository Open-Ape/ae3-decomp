/* matching device: multi-instruction asm (lui/nop/nop/sqrt.s/addiu), register pin $f2 with mtc1 asm */
typedef float Vector[4] __attribute__((aligned(16)));
extern void vu0_subtractVectors(Vector, const Vector, const Vector);
extern float vu0_dotProduct(const Vector, const Vector);

/* Return the line's two intersection parameters for a sphere with radius w. */
int i3d_intersectSphereLine(const Vector origin, const Vector direction, const Vector sphere, float *near, float *far)
{
    Vector delta;
    float radius = sphere[3];
    vu0_subtractVectors(delta, sphere, origin);
    float a = vu0_dotProduct(direction, direction);
    float b = vu0_dotProduct(delta, direction);
    float c = vu0_dotProduct(delta, delta) - radius * radius;
    float disc = b*b - a*c;
    if (disc < 0.0f)
        return 0;
    /* EE sqrt latency overlaps materializing the pool address of 1.0f. */
    const float *one;
    __asm__("lui %0,%%hi(D_007217C4)\n\t"
            "nop\n\tnop\n\tsqrt.s %1,%1\n\t"
            "addiu %0,%0,%%lo(D_007217C4)"
            : "=r"(one), "+f"(disc));
    float inverse = *one / a;
    if (near) *near = (b - disc) * inverse;
    if (far) *far = (b + disc) * inverse;
    return 0x111;
}

/* The ray rejects intersections behind its origin. A negative entry
 * clears the low hit bit while preserving the exit parameter. */
int i3d_intersectSphereRay(const Vector origin, const Vector direction, const Vector sphere, float *near, float *far)
{
    float enter, leave;
    int hits = i3d_intersectSphereLine(origin, direction, sphere, &enter, &leave);
    if (!hits) return 0;
    float first = enter;
    if (near) *near = first;
    if (far) *far = leave;
    /* Keep the entry value live while loading the comparison zero. */
    register float zero asm("$f2");
    __asm__("mtc1 $0,%0" : "=f"(zero), "+f"(first));
    if (first < zero) {
        if (leave < zero) return 0;
        --hits;
    }
    return hits;
}
