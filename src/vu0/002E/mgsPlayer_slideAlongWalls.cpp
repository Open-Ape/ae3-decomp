/* Slides a movement along the faces it runs into. The normals already handled are kept in the scratchpad: up to three
 * given ones, then the normal of every face that takes its part out of the movement. */
#include "common.h"

/* matching device: use VU0 arithmetic and its constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

/* Each face has five vectors: three corners, the normal and one more. */
struct Faces {
    s128 *vectors;
    s32 count;
};

extern "C" {
s32 mgsPlayer_isKnownNormal(s128 dir, s32 count); /* nearly parallel to one of the scratchpad normals */
s32 NearWalls_isFaceBehindPlane(Faces *, s32 face, s128 pos, s128 normal); /* no corner in front of a plane */
bool NearWalls_isFaceLow(Faces *, s32 face, f32 y); /* top corner less than about four units above y */
/* Parameter names are inferred. */
void mgsPlayer_slideAlongWalls(s128 *move, s128 pos, Faces *faces, s128 first, s128 plane, u8 usePlane, s128 extra, u8 useExtra,
                   f32 y);
}

static inline s128 raw(Vec v) { return (s128)v; }

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

static inline Vec products(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 dot(Vec a, Vec b)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(products(a, b)));
    return x;
}

static inline Vec unit(Vec v)
{
    /* matching device: keep the reduction in the register used by the reciprocal square root. */
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* matching device: the movement and the normals are 128-bit integers in memory, which orders their loads and stores. */
void mgsPlayer_slideAlongWalls(s128 *move, s128 pos, Faces *faces, s128 first, s128 plane, u8 usePlane, s128 extra, u8 useExtra,
                   f32 y)
{
    s128 *known = (s128 *)0x70000000;
    s128 dir = raw(unit((Vec)*move));
    s32 count = 0;

    *known = first;
    known++;
    count++;
    if (usePlane) {
        *known = plane;
        known++;
        count++;
    }
    if (useExtra) {
        *known = extra;
        known++;
        count++;
    }

    for (s32 i = 0; i < faces->count; i++) {
        s128 normal = faces->vectors[i * 5 + 3];
        if (dot((Vec)normal, (Vec)dir) > 0.0f)
            continue;
        if (mgsPlayer_isKnownNormal(normal, count))
            continue;
        if (usePlane && NearWalls_isFaceBehindPlane(faces, i, pos, plane))
            continue;
        if (NearWalls_isFaceLow(faces, i, y))
            continue;
        *move = raw(sub((Vec)*move, scale((Vec)normal, dot((Vec)normal, (Vec)*move))));
        *known = normal;
        known++;
        count++;
    }
}
