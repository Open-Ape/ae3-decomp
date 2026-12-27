typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Sphere_3C3BC0;

/* matching device: spheres and plain pointers here; the matched definitions take quadwords and vectors. */
void vu0_copyVector(Sphere_3C3BC0 *, void *);
int i3d_intersectCapsuleLine(void *, void *, void *, void *, float *, float *);

/* Ray against a sphere widened by the radius of a. Bit 0x01 marks a start inside. */
int i3d_intersectCapsuleSphereAlongRay(Sphere_3C3BC0 *a, void *b, void *c, void *d, float *near, float *far)
{
    Sphere_3C3BC0 wide;
    float enter, leave;
    int hits;

    vu0_copyVector(&wide, c);
    wide.w += a->w;
    hits = i3d_intersectCapsuleLine(a, b, &wide, d, &enter, &leave);
    if (!hits || leave < 0)
        return 0;
    if (enter < 0)
        hits ^= 1;
    if (near)
        *near = enter;
    if (far)
        *far = leave;
    return hits;
}
