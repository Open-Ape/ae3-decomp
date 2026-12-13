typedef float Vector[4] __attribute__((aligned(16)));

/* Keep the entry parameter in f1 for both ray tests. An entry behind
 * the origin toggles the low hit bit, an exit behind it rejects the ray. */
extern int func_003C3588(const Vector, const Vector, const Vector, const Vector, float *, float *);

int func_003C3648(const Vector origin, const Vector delta, const Vector base, const Vector axis, float *near, float *far)
{
    float enter, leave;
    int hits = func_003C3588(origin, delta, base, axis, &enter, &leave);
    if (!hits || leave < 0) return 0;
    register float entry __asm__("$f1") = enter;
    __asm__("" : "+f"(entry));
    if (entry < 0) hits ^= 1;
    if (near) *near = entry;
    if (far) *far = leave;
    return hits;
}

extern int func_003C3008(const Vector, const Vector, const Vector, const Vector, float *, float *);

int func_003C3A18(const Vector origin, const Vector delta, const Vector base, const Vector axis, float *near, float *far)
{
    float enter, leave;
    int hits = func_003C3008(origin, delta, base, axis, &enter, &leave);
    if (!hits || leave < 0) return 0;
    register float entry __asm__("$f1") = enter;
    __asm__("" : "+f"(entry));
    if (entry < 0) hits ^= 1;
    if (near) *near = entry;
    if (far) *far = leave;
    return hits;
}

extern int func_003C1E70(const Vector, const Vector, const Vector);

int func_003C2008(const Vector sphere, const Vector delta, const Vector bounds)
{
    Vector expanded;
    int i;
    for (i = 0; i < 3; i++) expanded[i] = bounds[i] + sphere[3];
    return func_003C1E70(sphere, delta, expanded);
}

extern void func_003BD3B0(Vector, const Vector, const Vector);
extern void func_003C3E00(Vector, const Vector *, const Vector);
extern int func_003C46C0(const Vector, const Vector, const Vector, float *, float *);

/* Transform the line into box space before clipping the parameter interval. */
int func_003C48A0(const Vector origin, const Vector delta, const Vector bounds, const Vector *matrix, float *near, float *far)
{
    Vector offset, local, direction;
    func_003BD3B0(offset, origin, matrix[3]);
    func_003C3E00(direction, matrix, delta);
    func_003C3E00(local, matrix, offset);
    return func_003C46C0(local, direction, bounds, near, far);
}

/* Start with the parameter intervals for a line, ray and segment. */
int func_003C4948(const Vector origin, const Vector delta, const Vector bounds, const Vector *matrix, float *near, float *far)
{
    float enter = -1e38f, leave = 1e38f;
    int hit = func_003C48A0(origin, delta, bounds, matrix, &enter, &leave);
    if (near) *near = enter;
    if (far) *far = leave;
    return hit;
}

int func_003C49B0(const Vector origin, const Vector delta, const Vector bounds, const Vector *matrix, float *near, float *far)
{
    float enter = 0, leave = 1e38f;
    int hit = func_003C48A0(origin, delta, bounds, matrix, &enter, &leave);
    if (near) *near = enter;
    if (far) *far = leave;
    return hit;
}

int func_003C4A10(const Vector origin, const Vector delta, const Vector bounds, const Vector *matrix, float *near, float *far)
{
    float enter = 0, leave = 1.0f;
    int hit = func_003C48A0(origin, delta, bounds, matrix, &enter, &leave);
    if (near) *near = enter;
    if (far) *far = leave;
    return hit;
}
