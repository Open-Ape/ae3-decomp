/* Finds the point of a triangle closest to a position. The triangle and the position are moved into the plane of the
   face, the position is dropped onto it, and a point outside is moved to the nearest edge or corner. The corners of
   the triangle are left in the plane's space. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31, -mno-check-zero-division and the VU0 constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

/* Layout inferred from the loads and the callers. */
struct Matrix { Vec x, y, z, pos; };
struct Triangle { Vec corner[3]; };

extern "C" {
void Matrix_construct(Matrix *); /* identity */
void Matrix_invert(Matrix *, const Matrix *); /* inverse */
/* matching device: the two vectors arrive as 128-bit integers, which keeps their VU0 copies separate. */
void mgsPlayer_getClosestPointOnTriangle(Vec *out, s128 pos, s128 normal, Triangle *face);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getZ(Vec v) { return getX((Vec)m2c_ee_pcpyud((s128)v, 0)); }

static inline s128 raw(Vec v) { return (s128)v; }

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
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

static inline Vec setY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: insert the new Y above X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline Vec cross(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return __builtin_mips5900_vmulbc(8, vz, vz, 1, v);
}

static inline Vec transform(const Matrix *m, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, m->x, v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, m->y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m->z, v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m->pos, v, 8, t);
}

/* The point of an edge closest to p. */
static inline Vec onEdge(Vec p, const Vec &start, const Vec &end, f32 low)
{
    Vec d = end;
    Vec a = start;
    Vec r = sub(p, a);
    d = sub(d, a);
    f32 length = __builtin_sqrtf(dot(d, d));
    d = scale(d, 1.0f / length);
    f32 t = dot(d, r);
    if (t > length)
        t = length;
    else
        t = t >? low;
    return add(a, scale(d, t));
}

void mgsPlayer_getClosestPointOnTriangle(Vec *out, s128 pos, s128 normal, Triangle *face)
{
    Matrix world, local;
    s32 outside = 0; /* one bit for every edge the position is outside of */
    Matrix_construct(&world);
    Matrix_construct(&local);

    /* The plane's space: X along the first edge, Y along the normal. */
    Vec origin = face->corner[0];
    Vec edge = sub(face->corner[1], origin);
    /* matching device: one variable holds the squared length and then the unit vector. */
    Vec x = __builtin_mips5900_vmul(15, edge, edge, edge);
    x = __builtin_mips5900_vaddbc(11, x, x, 2, x);
    x = __builtin_mips5900_vaddbc(15, x, x, 4, x);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, x, 1));
    x = __builtin_mips5900_vmulf(15, edge, inv, x);
    Vec y = (Vec)normal;
    world.y = y;
    world.pos = origin;
    world.x = x;
    world.z = cross(x, y);
    Matrix_invert(&local, &world);

    face->corner[0] = transform(&local, face->corner[0]);
    face->corner[1] = transform(&local, face->corner[1]);
    face->corner[2] = transform(&local, face->corner[2]);
    s128 q = raw(transform(&local, (Vec)pos));
    /* matching device: keep the position in a general register across the loop. */
    asm("" : "+r"(q));

    for (s32 i = 0; i < 3; i++) {
        Vec a = face->corner[i];
        Vec e = unit(setY(raw(sub(face->corner[(i + 1) % 3], a)), 0.0f));
        Vec r = unit(setY(raw(sub((Vec)q, a)), 0.0f));
        if (getX(e) * getZ(r) - getZ(e) * getX(r) <= 0.0f)
            outside |= 1 << i;
    }

    s128 p = raw(setY(q, 0.0f));
    if (outside == 1)
        p = raw(onEdge((Vec)p, face->corner[0], face->corner[1], 0.0f));
    else if (outside == 2)
        p = raw(onEdge((Vec)p, face->corner[1], face->corner[2], 0.0f));
    else if (outside == 3)
        p = (s128)face->corner[1];
    else if (outside == 4)
        p = raw(onEdge((Vec)p, face->corner[2], face->corner[0], 0.0f));
    else if (outside == 5)
        p = (s128)face->corner[0];
    else if (outside == 6)
        p = (s128)face->corner[2];
    *out = transform(&world, (Vec)p);
}
