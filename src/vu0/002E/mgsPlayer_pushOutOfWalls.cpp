/* Pushes a point out of the walls among a set of faces: every steep face that opposes the movement and reaches the
   given height moves the point away until it is a radius from the closest point on that face. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and the VU0 constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

/* Layout inferred from the loads and the callers. */
struct Buffer {
    Vec *data; /* five vectors per face: three corners, the normal, one unused here */
    s32 count;
};
struct Corner {
    s128 v;
    Corner() {}
};
struct Triangle { Corner corner[3]; };

extern "C" {
s32 mgsPlayer_isKnownNormal(Vec dir, s32 count); /* is dir one of the unit vectors in the scratchpad? */
s32 NearWalls_isFaceLow(Buffer *buffer, s32 face, f32 height);
void mgsPlayer_getClosestPointOnTriangle(Vec *out, Vec pos, Vec normal, Triangle *face); /* closest point on the face */
s32 mgsPlayer_pushOutOfWalls(Vec *point, Vec delta, Buffer *buffer, Vec normal, f32 height, f32 radius);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

static inline Vec products(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 dot(Vec a, Vec b) { return getX(products(a, b)); }

static inline Vec unit(Vec v)
{
    Vec d = products(v, v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return scale(v, inv);
}

static inline Vec unitY()
{
    Vec v; /* its lanes are written by the two operations */
    v = __builtin_mips5900_vsub(13, vz, vz, v);
    return __builtin_mips5900_vaddbc(2, vz, vz, 8, v);
}

static inline Vec setY(Vec v, f32 y)
{
    s128 xy;
    /* matching device: insert the new Y above X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), xy);
}

static inline s128 corner(Buffer *b, s32 face, s32 i)
{
    /* matching device: add the byte offset to the integer base for the operand order. */
    return *(s128 *)((face * 5 + i) * 16 + (s32)b->data);
}

s32 mgsPlayer_pushOutOfWalls(Vec *point, Vec delta, Buffer *buffer, Vec normal, f32 height, f32 radius)
{
    Vec dir = unit(delta);
    s32 moved = 0;
    Vec pos = (Vec)*(s128 *)point;
    /* The scratchpad holds the vectors that mgsPlayer_isKnownNormal compares with. */
    *(s128 *)0x70000000 = (s128)normal;
    for (s32 i = 0; i < buffer->count; i++) {
        Vec n = buffer->data[i * 5 + 3];
        if (__builtin_fabsf(dot(n, unitY())) > 0.17f)
            continue;
        if (dot(n, dir) > 0.0f)
            continue;
        if (mgsPlayer_isKnownNormal(n, 1))
            continue;
        if (NearWalls_isFaceLow(buffer, i, height))
            continue;
        Triangle face;
        Vec hit;
        face.corner[0].v = corner(buffer, i, 0);
        face.corner[1].v = corner(buffer, i, 1);
        face.corner[2].v = corner(buffer, i, 2);
        mgsPlayer_getClosestPointOnTriangle(&hit, pos, n, &face);
        /* matching device: keep both points in VU0 registers, loaded in this order. */
        Vec from = pos;
        asm("" : "+j"(from));
        Vec to = hit;
        asm("" : "+j"(to));
        Vec d = setY(sub(to, from), 0.0f);
        f32 length = __builtin_sqrtf(dot(d, d));
        if (length < radius) {
            moved = 1;
            pos = sub(from, scale(d, (radius + 0.001f - length) / length));
        }
    }
    *(s128 *)point = (s128)pos;
    return moved;
}
