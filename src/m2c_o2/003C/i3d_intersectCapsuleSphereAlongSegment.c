typedef float Vector[4] __attribute__((aligned(16)));

/* matching device: the definition takes pointers to packed quadwords. */
void vu0_copyVector(Vector, const Vector);
int i3d_intersectCapsuleLine(const Vector, const Vector, const Vector, const Vector, float *, float *);

/* Segment against a capsule grown by the radius of the segment. The parameters must meet the 0 to 1 range;
 * the hit flags drop the ends that lie outside of it. */
int i3d_intersectCapsuleSphereAlongSegment(const Vector origin, const Vector delta, const Vector base, const Vector axis,
                  float *near, float *far)
{
    Vector grown;
    float enter, leave;
    int hits;

    vu0_copyVector(grown, base);
    grown[3] += origin[3];
    hits = i3d_intersectCapsuleLine(origin, delta, grown, axis, &enter, &leave);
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
