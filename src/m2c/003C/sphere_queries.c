typedef float Vector[4] __attribute__((aligned(16)));

extern float i3d_distanceSqPointPoint(const Vector, const Vector);
extern float i3d_distanceSqPointLine(const Vector, const Vector, const Vector, float *);
extern float i3d_distanceSqPointRay(const Vector, const Vector, const Vector, float *);
extern float i3d_distanceSqPointSegment(const Vector, const Vector, const Vector, float *);

/* The fourth component holds the radius. Compare squared distances to
 * avoid a square root and count tangency as contact. */
int i3d_testSphereSphere(const Vector a, const Vector b)
{
    float radius = a[3] + b[3];
    float limit = radius * radius;
    return i3d_distanceSqPointPoint(a, b) <= limit;
}

/* Tells whether an endless line touches a sphere. */
int i3d_testSphereLine(const Vector sphere, const Vector origin, const Vector direction)
{
    float radius = sphere[3];
    float limit = radius * radius;
    return i3d_distanceSqPointLine(sphere, origin, direction, 0) <= limit;
}

/* Tells whether a ray touches a sphere. */
int i3d_testSphereRay(const Vector sphere, const Vector origin, const Vector direction)
{
    float radius = sphere[3];
    float limit = radius * radius;
    return i3d_distanceSqPointRay(sphere, origin, direction, 0) <= limit;
}

/* Tells whether a segment touches a sphere. */
int i3d_testSphereSegment(const Vector sphere, const Vector origin, const Vector direction)
{
    float radius = sphere[3];
    float limit = radius * radius;
    return i3d_distanceSqPointSegment(sphere, origin, direction, 0) <= limit;
}

/* Tells whether a sphere that moves along an endless line touches another sphere. */
int i3d_testSphereSphereAlongLine(const Vector sphere, const Vector origin, const Vector direction)
{
    float radius = sphere[3] + origin[3];
    float limit = radius * radius;
    return i3d_distanceSqPointLine(sphere, origin, direction, 0) <= limit;
}

/* Tells whether a sphere that moves along a ray touches another sphere. */
int i3d_testSphereSphereAlongRay(const Vector sphere, const Vector origin, const Vector direction)
{
    float radius = sphere[3] + origin[3];
    float limit = radius * radius;
    return i3d_distanceSqPointRay(sphere, origin, direction, 0) <= limit;
}

/* Tells whether a sphere touches another sphere on its way between two points. */
int i3d_testSphereSphereAlongSegment(const Vector sphere, const Vector origin, const Vector direction)
{
    float radius = sphere[3] + origin[3];
    float limit = radius * radius;
    return i3d_distanceSqPointSegment(sphere, origin, direction, 0) <= limit;
}

extern float i3d_distanceSqLineSegment(const Vector, const Vector, const Vector, const Vector, float *, float *);
extern float i3d_distanceSqRaySegment(const Vector, const Vector, const Vector, const Vector, float *, float *);
extern float i3d_distanceSqSegmentSegment(const Vector, const Vector, const Vector, const Vector, float *, float *);

/* Tells whether an endless line touches a capsule, given by start with radius and axis. */
int i3d_testCapsuleLine(const Vector a, const Vector da, const Vector b, const Vector db)
{
    float radius = a[3];
    float limit = radius * radius;
    return i3d_distanceSqLineSegment(b, db, a, da, 0, 0) <= limit;
}

/* Tells whether a ray touches a capsule. */
int i3d_testCapsuleRay(const Vector a, const Vector da, const Vector b, const Vector db)
{
    float radius = a[3];
    float limit = radius * radius;
    return i3d_distanceSqRaySegment(b, db, a, da, 0, 0) <= limit;
}

/* Tells whether a segment touches a capsule. */
int i3d_testCapsuleSegment(const Vector a, const Vector da, const Vector b, const Vector db)
{
    float radius = a[3];
    float limit = radius * radius;
    return i3d_distanceSqSegmentSegment(b, db, a, da, 0, 0) <= limit;
}

/* Tells whether a sphere that moves along an endless line touches a capsule. */
int i3d_testCapsuleSphereAlongLine(const Vector a, const Vector da, const Vector b, const Vector db)
{
    float radius = a[3] + b[3];
    float limit = radius * radius;
    return i3d_distanceSqLineSegment(b, db, a, da, 0, 0) <= limit;
}

/* Tells whether a sphere that moves along a ray touches a capsule. */
int i3d_testCapsuleSphereAlongRay(const Vector a, const Vector da, const Vector b, const Vector db)
{
    float radius = a[3] + b[3];
    float limit = radius * radius;
    return i3d_distanceSqRaySegment(b, db, a, da, 0, 0) <= limit;
}

/* Tells whether a sphere touches a capsule on its way between two points; the same as a test of two capsules. */
int i3d_testCapsuleSphereAlongSegment(const Vector a, const Vector da, const Vector b, const Vector db)
{
    float radius = a[3] + b[3];
    float limit = radius * radius;
    return i3d_distanceSqSegmentSegment(a, da, b, db, 0, 0) <= limit;
}

extern int i3d_testOrientedBoxLine(const Vector, const Vector, const Vector, const Vector *);
extern int i3d_testOrientedBoxRay(const Vector, const Vector, const Vector, const Vector *);
extern int i3d_testOrientedBoxSegment(const Vector, const Vector, const Vector, const Vector *);

/* Tells whether a sphere that moves along an endless line touches a turned box. */
int i3d_testOrientedBoxSphereAlongLine(const Vector origin, const Vector direction, const Vector extent, const Vector *frame)
{
    Vector expanded;
    expanded[0] = extent[0] + origin[3];
    expanded[1] = extent[1] + origin[3];
    expanded[2] = extent[2] + origin[3];
    return i3d_testOrientedBoxLine(origin, direction, expanded, frame);
}

/* Tells whether a sphere that moves along a ray touches a turned box. */
int i3d_testOrientedBoxSphereAlongRay(const Vector origin, const Vector direction, const Vector extent, const Vector *frame)
{
    Vector expanded;
    expanded[0] = extent[0] + origin[3];
    expanded[1] = extent[1] + origin[3];
    expanded[2] = extent[2] + origin[3];
    return i3d_testOrientedBoxRay(origin, direction, expanded, frame);
}

/* Tells whether a sphere touches a turned box on its way between two points. */
int i3d_testOrientedBoxSphereAlongSegment(const Vector origin, const Vector direction, const Vector extent, const Vector *frame)
{
    Vector expanded;
    expanded[0] = extent[0] + origin[3];
    expanded[1] = extent[1] + origin[3];
    expanded[2] = extent[2] + origin[3];
    return i3d_testOrientedBoxSegment(origin, direction, expanded, frame);
}
