/*
 * How strong a light is at a point.
 *
 * matching device: vectors, matrices and the region have types of their own here; with those of game/models/scene.h some
 * registers come out differently.
 */

#include "game/types.h"
#include "m2c_ee_packed.h"

typedef float Floats __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

struct Vector;

/* One lane of a vector, by its number. */
struct Lane {
    Vector *const vector;
    const s32 index;

    Lane(Vector *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
};

struct Vector {
    u128 quad;

    Vector() {}
    Vector(u128 bits) { quad = bits; }
    Vector(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: packs floats that are in integer registers; there is no builtin for that. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        quad = (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
    }
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    u128 v = vector->quad;
    s32 n = index * 4;
    u128 t;
    /* matching device: the shift by a number of bytes has no builtin; the waiting instructions are part of it. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(n), "r"(v));
    f32 f;
    /* matching device: a move from an integer to a float register that keeps the lower word. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline Vector operator-(Vector a, Vector b)
{
    Floats o;
    o = __builtin_mips5900_vsub(15, (Floats)a.quad, (Floats)b.quad, o);
    return Vector((u128)o);
}

struct Matrix { Vector x, y, z, position; };

/* Scene::LightManager::LightRegion of game/models/scene.h. */
struct LightRegion {
    Matrix matrix;          /* from the region into the world */
    Vector size;            /* half the edges of a box, or the radius in the first lane */
    Vector high, low;
    s32 shape;              /* -1 everywhere, 0 box, 1 sphere */
    s32 light;
};

static inline Vector absolute(const Vector &a)
{
    Floats o;
    o = __builtin_mips5900_vabs(15, (Floats)a.quad, o);
    return Vector((u128)o);
}

static inline f32 getX(Floats v)
{
    f32 f;
    /* matching device: a move from an integer to a float register that keeps the lower word. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 dot(const Vector &a, const Vector &b)
{
    Floats o;
    o = __builtin_mips5900_vmul(15, (Floats)a.quad, (Floats)b.quad, o);
    o = __builtin_mips5900_vaddbc(11, o, o, 2, o);
    o = __builtin_mips5900_vaddbc(15, o, o, 4, o);
    return getX(o);
}

static inline bool anyPositive(Vector &a)
{
    if (a[0] > 0.0f || a[1] > 0.0f || a[2] > 0.0f) return true;
    return false;
}

/* matching device: the comparison goes through a bool, as the result of a small function would. */
static inline bool isTrue(bool b) { return b; }

extern "C" f32 Vector_dot(Vector a, Vector b);       /* the sum of the products of the first three lanes */

/* 1 inside the region, 0 outside. Near the border it grows from 0 to 1: the last lane of the point is half the width of this
 * edge, which lies on both sides of the border. */
extern "C" f32 LightRegion_getWeight(LightRegion *self, Vector point)
{
    if (self->shape == -1) return 1.0f;
    if (self->shape == 0) {
        Vector way = point - self->matrix.position;
        f32 margin = point[3];
        /* How far the point is outside, along each edge of the box; negative inside. */
        Vector outside = absolute(Vector(dot(way, self->matrix.x), dot(way, self->matrix.y), dot(way, self->matrix.z), 0.0f));
        outside = outside - self->size - Vector(margin, margin, margin, 0.0f);
        if (anyPositive(outside)) return 0.0f;
        f32 nearest = margin * -2.0f;
        if (isTrue(nearest < outside[0])) nearest = outside[0];
        if (isTrue(nearest < outside[1])) nearest = outside[1];
        if (isTrue(nearest < outside[2])) nearest = outside[2];
        nearest = nearest / (margin * -2.0f) <? 1.0f;
        /* matching device: an empty statement that fixes the order around the minimum. */
        asm("" : "+f"(nearest));
        return nearest;
    }
    /* matching device: the number of the lane is a variable that is set before the call. */
    s32 last = 3;
    Vector way = point - self->matrix.position;
    f32 distance = __builtin_sqrtf(Vector_dot(way, way));
    f32 reach = self->size[0] + point[last];
    if (reach < distance) return 0.0f;
    return (reach - distance) / (point[last] * 2.0f) <? 1.0f;
}
