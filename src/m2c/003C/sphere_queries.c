typedef float Vector[4] __attribute__((aligned(16)));

extern float func_003C0A48(const Vector, const Vector);
extern float func_003C0A70(const Vector, const Vector, const Vector, float *);
extern float func_003C0B38(const Vector, const Vector, const Vector, float *);
extern float func_003C0C00(const Vector, const Vector, const Vector, float *);

/* The fourth component holds the radius. Compare squared distances to
 * avoid a square root and count tangency as contact. */
int func_003C2160(const Vector a, const Vector b)
{
    float radius = a[3] + b[3];
    float limit = radius * radius;
    return func_003C0A48(a, b) <= limit;
}

int func_003C21A0(const Vector sphere, const Vector origin, const Vector direction)
{
    float radius = sphere[3];
    float limit = radius * radius;
    return func_003C0A70(sphere, origin, direction, 0) <= limit;
}

int func_003C21E0(const Vector sphere, const Vector origin, const Vector direction)
{
    float radius = sphere[3];
    float limit = radius * radius;
    return func_003C0B38(sphere, origin, direction, 0) <= limit;
}

int func_003C2220(const Vector sphere, const Vector origin, const Vector direction)
{
    float radius = sphere[3];
    float limit = radius * radius;
    return func_003C0C00(sphere, origin, direction, 0) <= limit;
}

int func_003C2260(const Vector sphere, const Vector origin, const Vector direction)
{
    float radius = sphere[3] + origin[3];
    float limit = radius * radius;
    return func_003C0A70(sphere, origin, direction, 0) <= limit;
}

int func_003C22A8(const Vector sphere, const Vector origin, const Vector direction)
{
    float radius = sphere[3] + origin[3];
    float limit = radius * radius;
    return func_003C0B38(sphere, origin, direction, 0) <= limit;
}

int func_003C22F0(const Vector sphere, const Vector origin, const Vector direction)
{
    float radius = sphere[3] + origin[3];
    float limit = radius * radius;
    return func_003C0C00(sphere, origin, direction, 0) <= limit;
}

extern float func_003C1030(const Vector, const Vector, const Vector, const Vector, float *, float *);
extern float func_003C1470(const Vector, const Vector, const Vector, const Vector, float *, float *);
extern float func_003C17B0(const Vector, const Vector, const Vector, const Vector, float *, float *);

int func_003C2338(const Vector a, const Vector da, const Vector b, const Vector db)
{
    float radius = a[3];
    float limit = radius * radius;
    return func_003C1030(b, db, a, da, 0, 0) <= limit;
}

int func_003C2390(const Vector a, const Vector da, const Vector b, const Vector db)
{
    float radius = a[3];
    float limit = radius * radius;
    return func_003C1470(b, db, a, da, 0, 0) <= limit;
}

int func_003C23E8(const Vector a, const Vector da, const Vector b, const Vector db)
{
    float radius = a[3];
    float limit = radius * radius;
    return func_003C17B0(b, db, a, da, 0, 0) <= limit;
}

int func_003C2440(const Vector a, const Vector da, const Vector b, const Vector db)
{
    float radius = a[3] + b[3];
    float limit = radius * radius;
    return func_003C1030(b, db, a, da, 0, 0) <= limit;
}

int func_003C24A0(const Vector a, const Vector da, const Vector b, const Vector db)
{
    float radius = a[3] + b[3];
    float limit = radius * radius;
    return func_003C1470(b, db, a, da, 0, 0) <= limit;
}

int func_003C2500(const Vector a, const Vector da, const Vector b, const Vector db)
{
    float radius = a[3] + b[3];
    float limit = radius * radius;
    return func_003C17B0(a, da, b, db, 0, 0) <= limit;
}

extern int func_003C3E40(const Vector, const Vector, const Vector, const Vector *);
extern int func_003C3EC8(const Vector, const Vector, const Vector, const Vector *);
extern int func_003C4008(const Vector, const Vector, const Vector, const Vector *);

int func_003C4158(const Vector origin, const Vector direction, const Vector extent, const Vector *frame)
{
    Vector expanded;
    expanded[0] = extent[0] + origin[3];
    expanded[1] = extent[1] + origin[3];
    expanded[2] = extent[2] + origin[3];
    return func_003C3E40(origin, direction, expanded, frame);
}

int func_003C41A0(const Vector origin, const Vector direction, const Vector extent, const Vector *frame)
{
    Vector expanded;
    expanded[0] = extent[0] + origin[3];
    expanded[1] = extent[1] + origin[3];
    expanded[2] = extent[2] + origin[3];
    return func_003C3EC8(origin, direction, expanded, frame);
}

int func_003C41E8(const Vector origin, const Vector direction, const Vector extent, const Vector *frame)
{
    Vector expanded;
    expanded[0] = extent[0] + origin[3];
    expanded[1] = extent[1] + origin[3];
    expanded[2] = extent[2] + origin[3];
    return func_003C4008(origin, direction, expanded, frame);
}
