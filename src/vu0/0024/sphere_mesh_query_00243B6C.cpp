#include "common.h"

/* Field names are inferred from the query setup and from the mesh callback that fills the collector. */
struct Vec4 { u128 q; };
/* A vector with its own copy constructor: every copy goes through a stack slot. */
struct Point {
    u128 q;
    Point(const Point &o) { q = o.q; }
};
struct Rows { Vec4 row[4]; };
struct Matrix {
    Vec4 row[4];
    Matrix();
};
struct Sphere { Point center; f32 radius; u8 pad14[4]; u8 kind, excludedGroups; };
struct MeshShape { u8 pad0[0x20]; Rows matrix; };
struct Binding { u32 word[12]; };
/* The last lane of the center holds the radius. */
struct SphereQuery {
    union { u128 center; f32 lane[4]; };
    u8 pad10[0x10];
};

extern "C" void func_00441F40(Matrix *);
inline Matrix::Matrix() { func_00441F40(this); }

/* Receives the triangles of a mesh in world space. */
struct Collector {
    Matrix matrix;
    void *points, *normals, *attributes;
    s32 count;
    u8 kind, excludedGroups;
    Collector(void *p, void *n, void *a, u8 k, u8 g)
        : points(p), normals(n), attributes(a), count(0), kind(k), excludedGroups(g) {}
};

extern "C" {
void func_002427C0(Binding *, MeshShape *, Collector *);
s32 func_003BFDE8(Binding *, SphereQuery *, Rows *);

/* Collects the triangles of a mesh that touch a sphere and returns the collector's count. */
s32 func_00243B6C(MeshShape *self, Sphere *sphere, void *points, void *normals, void *attributes)
{
    Rows matrix = self->matrix;
    Binding binding;
    SphereQuery query;
    Collector collector(points, normals, attributes, sphere->kind, sphere->excludedGroups);
    func_002427C0(&binding, self, &collector);
    f32 radius = sphere->radius;
    /* matching device: read the radius before the center. */
    asm("" : "=m"(sphere->center) : "f"(radius));
    query.center = sphere->center.q;
    /* matching device: two unread copies of the center, whose stack stores retail keeps. */
    Point center(sphere->center), copy(center);
    query.lane[3] = radius;
    func_003BFDE8(&binding, &query, &matrix);
    return collector.count;
}
}
