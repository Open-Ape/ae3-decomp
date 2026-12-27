/* Tests whether the actor can grab an edge ahead of it: casts along its facing, builds the edge of the face it hits,
   and stores the point of that edge the actor should move to. Returns 1 when an edge was found. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and the VU0 constant vector.
   -funsafe-math-optimizations turns the division by the length into the single rsqrt.s of the original. */
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

/* matching device: vectors that stay in general registers, or are stored from them, are written as s128. */
namespace {
/* Layout inferred from the loads and the neighbouring functions. */
struct State {
    u8 pad0[0x210];
    s128 position;   /* 0x210 */
    s128 facing;     /* 0x220 */
    u8 pad230[0x110];
    s128 surface;    /* 0x340 */
    u8 pad350[0x10];
    s128 target;     /* 0x360 */
    u8 pad370[0x310];
    s128 worldInput; /* 0x680 */
    u8 pad690[0xA8];
    f32 height;      /* 0x738 */
    u8 pad73C[0x14];
#ifndef VERSION_SCPS_15096
    f32 scale;       /* 0x750, not in the Japanese version */
#endif
    u8 pad754[4];
#ifndef VERSION_SCPS_15096
    bool active;     /* 0x758, not in the Japanese version */
#endif
};
struct Hit {
    s128 point, normal;
    u8 pad20[12];
    u8 hit;
    u8 tail[3];
};
struct Buffer {
    u8 *data;
    s32 count;
    u8 pad8[8];
};
/* matching device: the empty constructor gives the original array construction loops. */
struct Corner {
    s128 v;
    Corner() {}
};
}

extern "C" {
void LineHit_constructAnyRadius(Hit *out, s128 from, s128 to, f32, s32, s32, s32);
void NearWalls_construct(Buffer *out, s128 pos, f32 radius, s32 filter, s32, s32);
/* matching device: corner array with vectors passed as s128. */
void NearWalls_getFacingQuad(Corner *out, Buffer *buffer, s128 dir, s128 pos);
f32 Vector_dot(s128, s128); /* dot product */
s32 MGSPlayerBody_findWall(State *self, f32 distance);
}

static inline Vec vec(s128 v) { return (Vec)v; }
static inline s128 bits(Vec v) { return (s128)v; }

static inline s128 add(s128 a, s128 b) { return bits(__builtin_mips5900_vadd(15, vec(a), vec(b), vec(a))); }
static inline s128 sub(s128 a, s128 b) { return bits(__builtin_mips5900_vsub(15, vec(a), vec(b), vec(a))); }
static inline s128 scale(s128 a, f32 s) { return bits(__builtin_mips5900_vmulf(15, vec(a), s, vec(a))); }

static inline f32 reciprocalRoot(Vec squared)
{
    return __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, squared, 1));
}

static inline s128 unit(s128 a)
{
    /* matching device: one variable holds the squared length and then the unit vector. */
    Vec v = vec(a);
    Vec d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = reciprocalRoot(d);
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return bits(d);
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getY(s128 v) { return getX(m2c_ee_prot3w(v)); }
static inline f32 getZ(s128 v) { return getX(m2c_ee_pcpyud(v, 0)); }

static inline f32 dot(s128 a, s128 b)
{
    Vec d = __builtin_mips5900_vmul(15, vec(a), vec(b), vec(a));
    /* matching device: each step of the sum has its own variable. */
    Vec e = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    Vec f = __builtin_mips5900_vaddbc(15, e, e, 4, e);
    return getX(bits(f));
}

static inline s128 makeVec(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 setW(s128 v, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), v);
}

static inline s128 setY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: the packed helper does not take a float in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline s128 up()
{
    Vec y = __builtin_mips5900_vsub(13, vz, vz, y);
    return bits(__builtin_mips5900_vaddbc(2, vz, vz, 8, y));
}

static inline s128 forward()
{
    Vec z = __builtin_mips5900_vsub(11, vz, vz, z);
    return bits(__builtin_mips5900_vaddbc(4, vz, vz, 8, z));
}

static inline s128 project(s128 base, s128 axis, s128 point)
{
    return setW(add(base, scale(axis, dot(axis, sub(point, base)))), 1.0f);
}

static inline f32 length(s128 v) { return __builtin_sqrtf(Vector_dot(v, v)); }

static inline void release(Buffer &buffer)
{
    if (buffer.data)
        delete[] buffer.data;
}

/* The stick points against the facing. */
static inline bool backwards(State *self)
{
    bool reverse = false;
    if (dot(self->facing, forward()) <= 0.9f && dot(self->facing, self->worldInput) < -0.9f)
        reverse = true;
    return reverse;
}

s32 MGSPlayerBody_findWall(State *self, f32 distance)
{
    Corner quad[4];
    Corner ends[2];
    Hit hit;
    Buffer buffer;

    s128 start = add(self->position, makeVec(0.0f, 6.0f, 0.0f, 0.0f));
    bool reverse = backwards(self);
    s128 end = reverse ? sub(start, scale(self->facing, 6.0f)) : add(start, scale(self->facing, distance));
    LineHit_constructAnyRadius(&hit, start, end, 0.0f, 0, 0, 0);
    if (!hit.hit)
        return 0;

    /* Only a vertical face that the actor looks at counts. */
    s128 normal = hit.normal;
    s128 point = setW(hit.point, 1.0f);
    if (__builtin_fabsf(dot(normal, up())) > 0.001f)
        return 0;
    if (__builtin_fabsf(dot(normal, self->facing)) < 0.92f)
        return 0;

    NearWalls_construct(&buffer, add(point, normal), 5.0f, 0, 0, 0);
    NearWalls_getFacingQuad(quad, &buffer, normal, add(point, normal));
    s128 span = sub(quad[0].v, quad[2].v);
    if (dot(span, span) < 25.0f) {
        release(buffer);
        return 0;
    }

    /* Keep the point 2.5 away from both side edges. */
    for (s32 i = 0; i < 2; ++i) {
        s128 corner = quad[2 * i].v;
        s128 offset = sub(point, corner);
        s128 side = unit(sub(quad[2 * i + 1].v, corner));
        Vec away = vec(sub(offset, scale(side, dot(side, offset))));
        /* matching device: hold the distance vector in its own register and keep vf1 free. */
        asm("" : "+j"(away) : : "vf1");
        /* matching device: one variable holds the squared length and then the unit vector. */
        Vec d = __builtin_mips5900_vmul(15, away, away, away);
        d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
        d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
        if (getX(bits(d)) < 6.25f) {
            f32 inv = reciprocalRoot(d);
            d = __builtin_mips5900_vmulf(15, away, inv, d);
            f32 y = getY(point);
            point = setY(add(scale(bits(d), 2.5f), corner), y);
        }
    }

    ends[0].v = setY(quad[0].v, self->height);
    ends[1].v = setY(quad[2].v, self->height);
    point = add(point, normal);
    self->surface = normal;
    self->target = makeVec(getX(point), getY(self->position), getZ(point), 1.0f);

    /* Shorten the edge at both ends and put the target on it. */
    s128 along = unit(sub(ends[1].v, ends[0].v));
    ends[0].v = add(ends[0].v, scale(along, 2.6999998f));
    ends[1].v = sub(ends[1].v, scale(along, 2.6999998f));
    self->target = project(ends[0].v, along, self->position);
    f32 size = length(sub(ends[1].v, ends[0].v));
    f32 t = dot(along, sub(self->target, ends[0].v)) / size;
    if (t > 1.0f)
        self->target = ends[1].v;
    else if (t < 0.0f)
        self->target = ends[0].v;
#ifndef VERSION_SCPS_15096
    self->active = true;
#endif
    release(buffer);
    return 1;
}
