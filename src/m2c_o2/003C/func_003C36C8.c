/* matching device: the hit bits are used here; the matched definition is declared void and names its first two and
   last two arguments as words. */
int func_003C3588(void *, void *, void *, void *, float *, float *);

/* Clips the line query to the range 0..1. Bits 0x01 and 0x10 mark an end that lies outside. */
int func_003C36C8(void *a, void *b, void *c, void *d, float *near, float *far)
{
    float enter, leave;
    int hits = func_003C3588(a, b, c, d, &enter, &leave);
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
