/* matching device: -O2 -G0 */
typedef float Vector[4] __attribute__((aligned(16)));
int i3d_intersectSphereLine(const Vector, const Vector, const Vector, float *, float *);

/* Finds where a segment enters and leaves a sphere; flags 0x01 and 0x10 tell which of the two lies on the segment. */
int i3d_intersectSphereSegment(const Vector origin, const Vector direction, const Vector sphere, float *near, float *far)
{
    float enter, leave;
    int hits = i3d_intersectSphereLine(origin, direction, sphere, &enter, &leave);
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
