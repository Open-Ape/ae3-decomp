typedef float Vector[4] __attribute__((aligned(16)));
extern void func_003BD3B0(Vector, const Vector, const Vector);
extern void func_003BD338(Vector, const Vector, float);
extern float func_003BD470(const Vector, const Vector);

/* Squared distance to a line, ray, or segment, with optional projection parameter. */
float func_003C0A70(const Vector point, const Vector origin, const Vector delta, float *parameter)
{
    Vector offset, projected;
    func_003BD3B0(offset, point, origin);
    float length2 = func_003BD470(delta, delta);
    __asm__("" : "+f"(length2));
    float t;
    if (length2 > 0) {
        t = func_003BD470(offset, delta) / length2;
        func_003BD338(projected, delta, t);
        func_003BD3B0(offset, offset, projected);
    } else {
        t = 0;
    }
    if (parameter) *parameter = t;
    return func_003BD470(offset, offset);
}

float func_003C0B38(const Vector point, const Vector origin, const Vector delta, float *parameter)
{
    Vector offset, projected;
    func_003BD3B0(offset, point, origin);
    float t = func_003BD470(offset, delta);
    if (t <= 0) t = 0;
    else {
        t /= func_003BD470(delta, delta);
        func_003BD338(projected, delta, t);
        func_003BD3B0(offset, offset, projected);
    }
    if (parameter) *parameter = t;
    return func_003BD470(offset, offset);
}

float func_003C0C00(const Vector point, const Vector origin, const Vector delta, float *parameter)
{
    Vector offset, projected;
    func_003BD3B0(offset, point, origin);
    float t = func_003BD470(offset, delta);
    if (t <= 0) t = 0;
    else {
        float length2 = func_003BD470(delta, delta);
        if (length2 <= t) {
            t = 1;
            func_003BD3B0(offset, offset, delta);
        } else {
            t /= length2;
            func_003BD338(projected, delta, t);
            func_003BD3B0(offset, offset, projected);
        }
    }
    if (parameter) *parameter = t;
    return func_003BD470(offset, offset);
}

extern int func_003C1F08(const Vector, const Vector, const Vector);

/* Reject rays outside a face that point away from the box or run parallel. */
int func_003C1F58(const Vector start, const Vector direction, const Vector extent)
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
    return func_003C1F08(start, direction, extent);
}
