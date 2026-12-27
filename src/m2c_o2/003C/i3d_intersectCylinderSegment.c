/* matching device: the hit bits are used here; the matched definition is declared void and names its first two and
   last two arguments as words. */
int i3d_intersectCylinderLine(void *, void *, void *, void *, float *, float *);

/* Clips the line query to the range 0..1. Bits 0x01 and 0x10 mark an end that lies outside. */
int i3d_intersectCylinderSegment(void *a, void *b, void *c, void *d, float *near, float *far)
{
    float enter, leave;
    int hits = i3d_intersectCylinderLine(a, b, c, d, &enter, &leave);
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
