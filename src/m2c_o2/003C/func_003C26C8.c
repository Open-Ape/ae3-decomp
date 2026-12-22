/* Diagnostic draft only. matching device: -O2 -G0. */
typedef float Vector[4] __attribute__((aligned(16)));
int func_003C2548(const Vector, const Vector, const Vector, float *, float *);

int func_003C26C8(const Vector origin, const Vector direction, const Vector sphere, float *near, float *far)
{
    float enter, leave;
    int hits = func_003C2548(origin, direction, sphere, &enter, &leave);
    if (!hits)
        return 0;
    if (near)
        *near = enter;
    if (far)
        *far = leave;
    if (leave < 0 || enter > 1)
        return 0;
    if (enter < 0)
        --hits;
    if (leave > 1)
        hits -= 16;
    return hits;
}
