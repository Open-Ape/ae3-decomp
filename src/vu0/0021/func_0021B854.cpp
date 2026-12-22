#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* A walkable triangle. Names are inferred. */
struct Triangle {
    u8 pad0[0x40];
    Vec corner[3];
};

extern "C" {
f32 func_004748AC(Vec, Vec);
Vec func_0047DACC(Vec, f32);
Vec func_0021B854(Triangle *, Vec, Vec);
}

static inline f32 GetX(Vec v)
{
    f32 x;
    /* matching device: low word of a vector as a float */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 Length(Vec v)
{
    v = __builtin_mips5900_vmul(15, v, v, v);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    return __builtin_sqrtf(GetX(v));
}

static inline Vec Up()
{
    register Vec unit asm("vf0"); /* matching device: use the VU0 constant for world up. */
    Vec up;
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    return up;
}

static inline Vec Cross(Vec a, Vec b)
{
    Vec acc = __builtin_mips5900_vopmula(a, b);
    return __builtin_mips5900_vopmsub(acc, b, a);
}

/* Shortens the distance along a ray to where it leaves across one edge. */
static inline f32 ClipEdge(Vec from, Vec to, Vec start, Vec direction, f32 distance)
{
    Vec up = Up();
    Vec edge = __builtin_mips5900_vsub(15, to, from, edge);
    Vec normal = Cross(up, func_0047DACC(edge, 0.0f));
    f32 speed = func_004748AC(normal, direction);
    if (speed < 0.0f) {
        f32 cut = func_004748AC(from, normal);
        cut -= func_004748AC(normal, start);
        cut /= speed;
        cut = cut >? 0.0f;
        return cut <? distance;
    }
    return distance;
}

/* Where the segment from start to end leaves the triangle, or its end. */
Vec func_0021B854(Triangle *self, Vec start, Vec end)
{
    Vec way = __builtin_mips5900_vsub(15, end, start, way);
    f32 distance = Length(way);
    Vec direction = __builtin_mips5900_vmulf(15, way, 1.0f / distance, direction);
    distance = ClipEdge(self->corner[0], self->corner[1], start, direction, distance);
    distance = ClipEdge(self->corner[1], self->corner[2], start, direction, distance);
    distance = ClipEdge(self->corner[2], self->corner[0], start, direction, distance);
    Vec step = __builtin_mips5900_vmulf(15, direction, distance, step);
    return __builtin_mips5900_vadd(15, start, step, step);
}
