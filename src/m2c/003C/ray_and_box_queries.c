typedef float Vector[4] __attribute__((aligned(16)));

/* Keep the entry parameter in f1 for both ray tests. An entry behind
 * the origin toggles the low hit bit, an exit behind it rejects the ray. */
extern int i3d_intersectCylinderLine(const Vector, const Vector, const Vector, const Vector, float *, float *);

/* Finds where a ray enters and leaves a cylinder; the lowest flag is missing when the ray starts inside. */
int i3d_intersectCylinderRay(const Vector origin, const Vector delta, const Vector base, const Vector axis, float *near, float *far)
{
    float enter, leave;
    int hits = i3d_intersectCylinderLine(origin, delta, base, axis, &enter, &leave);
    if (!hits || leave < 0) return 0;
    register float entry __asm__("$f1") = enter;
    __asm__("" : "+f"(entry));
    if (entry < 0) hits ^= 1;
    if (near) *near = entry;
    if (far) *far = leave;
    return hits;
}

extern int i3d_intersectCapsuleLine(const Vector, const Vector, const Vector, const Vector, float *, float *);

/* Finds where a ray enters and leaves a capsule; the lowest flag is missing when the ray starts inside. */
int i3d_intersectCapsuleRay(const Vector origin, const Vector delta, const Vector base, const Vector axis, float *near, float *far)
{
    float enter, leave;
    int hits = i3d_intersectCapsuleLine(origin, delta, base, axis, &enter, &leave);
    if (!hits || leave < 0) return 0;
    register float entry __asm__("$f1") = enter;
    __asm__("" : "+f"(entry));
    if (entry < 0) hits ^= 1;
    if (near) *near = entry;
    if (far) *far = leave;
    return hits;
}

extern int i3d_testBoxSegment(const Vector, const Vector, const Vector);

/* Tells whether a sphere touches a box around the origin on its way between two points; at the corners the test is a
 * little too generous. */
int i3d_testBoxSphereAlongSegment(const Vector sphere, const Vector delta, const Vector bounds)
{
    Vector expanded;
    int i;
    for (i = 0; i < 3; i++) expanded[i] = bounds[i] + sphere[3];
    return i3d_testBoxSegment(sphere, delta, expanded);
}

extern void vu0_subtractVectors(Vector, const Vector, const Vector);
extern void i3d_rotateIntoFrame(Vector, const Vector *, const Vector);
extern int i3d_clipLineToBox(const Vector, const Vector, const Vector, float *, float *);

/* Transform the line into box space before clipping the parameter interval. */
int i3d_clipLineToOrientedBox(const Vector origin, const Vector delta, const Vector bounds, const Vector *matrix, float *near, float *far)
{
    Vector offset, local, direction;
    vu0_subtractVectors(offset, origin, matrix[3]);
    i3d_rotateIntoFrame(direction, matrix, delta);
    i3d_rotateIntoFrame(local, matrix, offset);
    return i3d_clipLineToBox(local, direction, bounds, near, far);
}

/* Start with the parameter intervals for a line, ray and segment. */
int i3d_intersectOrientedBoxLine(const Vector origin, const Vector delta, const Vector bounds, const Vector *matrix, float *near, float *far)
{
    float enter = -1e38f, leave = 1e38f;
    int hit = i3d_clipLineToOrientedBox(origin, delta, bounds, matrix, &enter, &leave);
    if (near) *near = enter;
    if (far) *far = leave;
    return hit;
}

/* Finds where a ray enters and leaves a turned box, and through which faces. */
int i3d_intersectOrientedBoxRay(const Vector origin, const Vector delta, const Vector bounds, const Vector *matrix, float *near, float *far)
{
    float enter = 0, leave = 1e38f;
    int hit = i3d_clipLineToOrientedBox(origin, delta, bounds, matrix, &enter, &leave);
    if (near) *near = enter;
    if (far) *far = leave;
    return hit;
}

/* Finds where a segment enters and leaves a turned box, and through which faces. */
int i3d_intersectOrientedBoxSegment(const Vector origin, const Vector delta, const Vector bounds, const Vector *matrix, float *near, float *far)
{
    float enter = 0, leave = 1.0f;
    int hit = i3d_clipLineToOrientedBox(origin, delta, bounds, matrix, &enter, &leave);
    if (near) *near = enter;
    if (far) *far = leave;
    return hit;
}
