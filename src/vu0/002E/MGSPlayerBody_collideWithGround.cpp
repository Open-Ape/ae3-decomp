#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: use VU0 arithmetic and its constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

namespace {
/* Layout inferred from the two segment tests and the contact updates. */
struct Actor {
    u8 pad[0x210];
    Vec pos, dir, delta;
    u8 pad240[0xC0];
    Vec normal, points[3];
    u8 pad340[0x3B4];
    u32 flags;
    u8 pad6F8[0x38];
    f32 speed, pad734, height;
#ifdef VERSION_SCPS_15096
    u8 pad73C[0x28];
#else
    u8 pad73C[0x30];
#endif
    void *surface;
};

struct Hit {
    Vec point, normal;
    u8 pad20[8];
    s32 index;
    u8 hit;
};
}

extern "C" {
extern const f32 D_006FFDB4;
void LineHit_constructAnyRadius(Hit *, Vec, Vec, s32, f32, s32, s32);
void *getWallAttribute(s32);
s32 mgsPlayer_findFaceAt(Vec *, m2c_ee_v2di, Vec);
void mgsPlayer_getClosestPointOnTriangle(Vec *, Vec, Vec, Vec *);
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec scale(Vec a, f32 s)
{
    return __builtin_mips5900_vmulf(15, a, s, a);
}

static inline Vec products(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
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

static inline Vec setW(Vec v, f32 w)
{
    /* matching device: interleave the new W with the original XYZ. */
    s128 t = m2c_ee_ppacw_bits(w, (s128)v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(t), (s128)v);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(Vec v)
{
    return getX((Vec)m2c_ee_prot3w((s128)v));
}

static inline Vec setY(Vec v, f32 y)
{
    s128 lo;
    /* matching device: put Y beside X and retain the high pair. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

static inline Vec up()
{
    Vec y = __builtin_mips5900_vsub(13, vz, vz, y);
    return __builtin_mips5900_vaddbc(2, vz, vz, 8, y);
}

static inline f32 absDot(Vec a, Vec b)
{
    return __builtin_fabsf(getX(products(a, b)));
}

/* Finds the ground below the player, puts him on it, keeps him from walking off an edge and returns -1 if there is no
 * footing. */
extern "C" s32 MGSPlayerBody_collideWithGround(Actor *s, u8, u8 adjust)
{
    Hit here, ahead;
    s32 result = -1;
    f32 oldHeight = s->height;

    /* matching device: keep the height reset after the segment length calculation. */
    f32 invalid = D_006FFDB4;
    asm("swc1 %1,%0" : "=m"(s->height) : "f"(invalid));

    Vec top = add(s->pos, (Vec)m2c_ee_vec4_bits(0, 5.0f, 0, 0));
    /* matching device: keep the first endpoint live in vf2. */
    register Vec bottom asm("vf2") = sub(top, (Vec)m2c_ee_vec4_bits(0, 55.0f - getY(s->delta), 0, 0));
    Vec horizontal = setY(s->delta, 0.0f);
    Vec nextTop = add(top, horizontal);

    /* matching device: save the endpoint independently of the call argument. */
    Vec saved;
    asm("qmfc2 %0,%1" : "=r"(saved) : "j"(bottom), "j"(nextTop));
    Vec nextBottom = add(bottom, horizontal);
    LineHit_constructAnyRadius(&here, top, bottom, 0, 0.0f, 0, 0);
    LineHit_constructAnyRadius(&ahead, nextTop, nextBottom, 0, 0.0f, 0, 0);

    if (!here.hit)
        return -1;
    if (ahead.hit && absDot(up(), setW(ahead.normal, 0.0f)) >= 98.0f) {
        s->delta = __builtin_mips5900_vmulbc(15, s->delta, vz, 1, s->delta);
        s->speed = 0;
        s->height = oldHeight;
        return 0;
    }

    /* matching device: the packed pair survives the surface lookup without a vector copy. */
    m2c_ee_v2di point = (m2c_ee_v2di)setW(here.point, 1.0f);
    s->normal = here.normal;
    if (absDot(s->normal, up()) < 0.1f)
        return -1;
    f32 y = getY((Vec)point);
    f32 gap = getY(saved) + 50.0f - y;
    s->height = y;
    s->surface = getWallAttribute(here.index);
    if (gap <= 1.0f) {
        s->pos = setY(s->pos, s->height);
        s->speed = 0;
    }
    mgsPlayer_findFaceAt(s->points, point, s->normal);

    if (ahead.hit) {
        m2c_ee_v2di nextPoint = (m2c_ee_v2di)setW(ahead.point, 1.0f);
        /* matching device: test the low byte of each full-word contact flag. */
        s32 valid = false;
        if (absDot(ahead.normal, up()) >= 0.1f) {
            f32 rise = getY((Vec)nextPoint) - s->height;
            if (rise < 1.0f && rise > -19.0f)
                valid = true;
        }
        if ((u8)valid) {
            s->normal = ahead.normal;
            f32 y = getY((Vec)nextPoint);
            f32 distance = getY(nextBottom) + 50.0f - y;
            s->height = y;
            s32 land = false;
            if (getY(s->delta) < 0.0f && distance <= 1.0f)
                land = true;
            if ((u8)land) {
                s->pos = setY(s->pos, s->height);
                s->delta = setY(s->delta, 0.0f);
                s->speed = 0;
                result = 0;
            }
            return result;
        }
    }

    if (!adjust || (s->flags & 0x22000))
        return -1;

    Vec projected;
    /* matching device: set up the output address before passing the triangle. */
    Vec *out = &projected;
    Vec middle = scale(add(s->points[0], s->points[1]), 0.5f);
    Vec center = add(scale(s->points[2], 0.3333333f), scale(middle, 0.6666666f));
    mgsPlayer_getClosestPointOnTriangle(out, add(s->pos, s->delta), s->normal, s->points);
    Vec step = scale(unit(sub(center, projected)), 0.1f);
    s->delta = sub(add(projected, step), s->pos);
    return 0;
}
