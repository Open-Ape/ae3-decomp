/* matching device: -O2 -G0 */
int i3d_intersectCapsuleLine(void *, void *, void *, void *, float *, float *);

/* Finds where a segment enters and leaves a capsule; flags 0x01 and 0x10 tell which of the two lies on the segment. */
int i3d_intersectCapsuleSegment(void *a, void *b, void *c, void *d, float *near, float *far)
{
    float enter, leave;
    int hits = i3d_intersectCapsuleLine(a, b, c, d, &enter, &leave);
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
