typedef float Vector[4] __attribute__((aligned(16)));

/* matching device: the definition takes pointers to packed quadwords. */
void func_003BD2E0(Vector, const Vector);
int func_003C3008(const Vector, const Vector, const Vector, const Vector, float *, float *);

/* Segment against a capsule grown by the radius of the segment. The parameters must meet the 0 to 1 range;
 * the hit flags drop the ends that lie outside of it. */
int func_003C3C90(const Vector origin, const Vector delta, const Vector base, const Vector axis,
                  float *near, float *far)
{
    Vector grown;
    float enter, leave;
    int hits;

    func_003BD2E0(grown, base);
    grown[3] += origin[3];
    hits = func_003C3008(origin, delta, grown, axis, &enter, &leave);
    if (!hits || enter > 1 || leave < 0)
        return 0;
    if (enter < 0)
        hits ^= 1;
    if (leave > 1)
        hits ^= 16;
    if (near)
        *near = enter;
    if (far)
        *far = leave;
    return hits;
}
