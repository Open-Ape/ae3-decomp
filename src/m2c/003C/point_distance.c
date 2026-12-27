typedef float Vector[4] __attribute__((aligned(16)));
extern void vu0_subtractVectors(Vector, const Vector, const Vector);
extern void vu0_scaleVector(Vector, const Vector, float);
extern float vu0_dotProduct(const Vector, const Vector);

/* Squared distance to a line, ray, or segment, with optional projection parameter. */
float i3d_distanceSqPointLine(const Vector point, const Vector origin, const Vector delta, float *parameter)
{
    Vector offset, projected;
    vu0_subtractVectors(offset, point, origin);
    float length2 = vu0_dotProduct(delta, delta);
    __asm__("" : "+f"(length2));
    float t;
    if (length2 > 0) {
        t = vu0_dotProduct(offset, delta) / length2;
        vu0_scaleVector(projected, delta, t);
        vu0_subtractVectors(offset, offset, projected);
    } else {
        t = 0;
    }
    if (parameter) *parameter = t;
    return vu0_dotProduct(offset, offset);
}

/* Returns the squared distance between a point and a ray, and on request the parameter of the nearest point. */
float i3d_distanceSqPointRay(const Vector point, const Vector origin, const Vector delta, float *parameter)
{
    Vector offset, projected;
    vu0_subtractVectors(offset, point, origin);
    float t = vu0_dotProduct(offset, delta);
    if (t <= 0) t = 0;
    else {
        t /= vu0_dotProduct(delta, delta);
        vu0_scaleVector(projected, delta, t);
        vu0_subtractVectors(offset, offset, projected);
    }
    if (parameter) *parameter = t;
    return vu0_dotProduct(offset, offset);
}

/* Returns the squared distance between a point and a segment, and on request the parameter of the nearest point. */
float i3d_distanceSqPointSegment(const Vector point, const Vector origin, const Vector delta, float *parameter)
{
    Vector offset, projected;
    vu0_subtractVectors(offset, point, origin);
    float t = vu0_dotProduct(offset, delta);
    if (t <= 0) t = 0;
    else {
        float length2 = vu0_dotProduct(delta, delta);
        if (length2 <= t) {
            t = 1;
            vu0_subtractVectors(offset, offset, delta);
        } else {
            t /= length2;
            vu0_scaleVector(projected, delta, t);
            vu0_subtractVectors(offset, offset, projected);
        }
    }
    if (parameter) *parameter = t;
    return vu0_dotProduct(offset, offset);
}

extern int i3d_testBoxLine(const Vector, const Vector, const Vector);

/* Reject rays outside a face that point away from the box or run parallel. */
int i3d_testBoxRay(const Vector start, const Vector direction, const Vector extent)
{
    Vector gap, product;
    float x = extent[0], y = extent[1], z = extent[2];
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "vabs.xyzw $vf5, $vf4\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(gap), "r"(start) : "memory");
    __asm__ volatile(
        "lqc2 $vf1, 0(%1)\n\t"
        "lqc2 $vf2, 0(%2)\n\t"
        "vmul.xyzw $vf3, $vf1, $vf2\n\t"
        "sqc2 $vf3, 0(%0)"
        : : "r"(product), "r"(start), "r"(direction) : "memory");
    float gx = gap[0], gy = gap[1], gz = gap[2];
    float py = product[1], px = product[0], pz = product[2];
    if ((gx > x && px >= 0) ||
        (gy > y && py >= 0) ||
        (gz > z && pz >= 0)) return 0;
    return i3d_testBoxLine(start, direction, extent);
}
