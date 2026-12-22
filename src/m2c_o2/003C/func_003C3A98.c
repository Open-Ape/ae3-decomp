/* matching device: diagnostic settings -O2 -G0 for the closest instruction order. */
int func_003C3008(void *, void *, void *, void *, float *, float *);

int func_003C3A98(void *a, void *b, void *c, void *d, float *near, float *far)
{
    float enter, leave;
    int hits = func_003C3008(a, b, c, d, &enter, &leave);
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
