/* Looks for a ledge in front of the actor, or below its feet, that is wide enough to hold. The ends of the edge are
 * moved in from side walls and the target point is clamped between them. Returns 2 for a ledge above, 1 for a ledge
 * below and 0 for none. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -funsafe-math-optimizations folds division by the length into rsqrt.s. */
/* matching device: use VU0 arithmetic and its constant vector. */
typedef float V4 __attribute__((vector_size(16)));
register V4 vz asm("vf0");

typedef s128 Vec;

/* Layout inferred from the segment queries and motion updates. */
struct State {
    u8 pad0[0x210];
    Vec pos, dir, delta;
    u8 pad240[0xC0];
    Vec normal;
    u8 pad310[0x30];
    Vec surface;
    u8 pad350[0x10];
    Vec target;
    u8 pad370[0x310];
    Vec input;
    u8 pad690[0x64];
    u32 flags;
    u8 pad6F8[0x40];
    f32 height;
    u8 pad73C[0x1C];
    u8 active;
    u8 pad759[0x1B];
    s32 filter;
};
struct Hit {
    Vec point, normal;
    u8 pad20[12], hit;
};
struct Buffer {
    u8 *data;
    s32 count;
    u8 pad8[8];
};

/* matching device: the empty constructor gives the original array construction loops. */
struct Corner {
    Vec v;
    Corner() {}
};

extern "C" {
/* matching device: the points and vectors are passed as 128-bit integers. */
void LineHit_constructAnyRadius(Hit *, Vec, Vec, s32, f32, s32, s32);
void NearWalls_construct(Buffer *, Vec, s32, s32, s32, f32);
void NearWalls_getFacingQuad(Corner *, Buffer *, Vec, Vec);
f32 Vector_dot(V4, V4);
s32 MGSPlayerBody_findLedge(State *);
}

static inline V4 v4(Vec v) { return *(V4 *)&v; }
static inline Vec vec(V4 v) { Vec r; *(V4 *)&r = v; return r; }
static inline Vec add(Vec a, Vec b) { V4 d = __builtin_mips5900_vadd(15, v4(a), v4(b), v4(a)); return vec(d); }
static inline Vec sub(Vec a, Vec b) { V4 d = __builtin_mips5900_vsub(15, v4(a), v4(b), v4(a)); return vec(d); }
static inline Vec scale(Vec a, f32 s) { V4 d = __builtin_mips5900_vmulf(15, v4(a), s, v4(a)); return vec(d); }
static inline Vec yOffset(f32 y) { return m2c_ee_vec4_bits(0, y, 0, 0); }

static inline Vec keep(Vec v)
{
    /* matching device: keep the value in a general register. */
    asm("" : "+r"(v));
    return v;
}

static inline Vec lane(Vec v)
{
    V4 d = v4(v);
    /* matching device: keep the value in a vector register. */
    asm("" : "+j"(d));
    return vec(d);
}

static inline Vec addKeep(Vec a, Vec b)
{
    Vec r = add(a, b);
    /* matching device: give the sum its own general register beside the offset. */
    asm("" : "+r"(r) : "r"(b));
    return r;
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(Vec v) { return getX(m2c_ee_prot3w(v)); }

static inline f32 dot(Vec a, Vec b)
{
    V4 d = __builtin_mips5900_vmul(15, v4(a), v4(b), v4(a));
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return getX((s128)d);
}

static inline Vec unit(Vec v)
{
    /* matching device: one variable holds the squared length and then the unit vector. */
    V4 d = __builtin_mips5900_vmul(15, v4(v), v4(v), v4(v));
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v4(v), inv, d);
    return vec(d);
}

static inline Vec up()
{
    /* matching device: the two masked writes define all four lanes. */
    V4 y = __builtin_mips5900_vsub(13, vz, vz, y);
    y = __builtin_mips5900_vaddbc(2, vz, vz, 8, y);
    return vec(y);
}

static inline Vec setY(Vec v, f32 y)
{
    s128 xy;
    /* matching device: put Y beside X and retain the high pair. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline Vec setW(Vec v, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), v);
}

static inline f32 length(Vec d) { return __builtin_sqrtf(Vector_dot(v4(d), v4(d))); }

static inline f32 getW(Vec p) { return getX(m2c_ee_prot3w(m2c_ee_pcpyud(p, 0))); }

static inline Vec interpolate(Vec a, Vec b, f32 t) { return add(scale(a, 1.0f - t), scale(b, t)); }

static inline void release(Buffer &b)
{
    if (b.data)
        delete[] b.data;
}

static inline void probe(Hit *hit, Vec a, Vec b) { LineHit_constructAnyRadius(hit, a, b, 0, 0.0f, 0, 0); }

s32 MGSPlayerBody_findLedge(State *self)
{
    Corner edge[4];
    Hit front;
    Buffer buffer;
    /* matching device: the probe points share variables. */
    Vec from, to, start, near, lowFoot, lowPoint;
    V4 foot, point;

    from = setY(self->pos, self->height + 1.0f);
    foot = v4(from);
    probe(&front, from, keep(add(from, scale(self->dir, 8.0f))));
    if (front.hit) {
        if (__builtin_fabsf(dot(front.normal, up())) > 0.0001f)
            return 0;
        Vec center = add(setW(front.point, 1.0f), front.normal);
        NearWalls_construct(&buffer, center, 0, 0, 0, 2.0f);
        NearWalls_getFacingQuad(edge, &buffer, front.normal, center);
        f32 rise = getY(edge[0].v) - self->height;
        if (rise < 4.999f || rise >= 10.5f || length(sub(edge[0].v, edge[2].v)) < 5.0f) {
            release(buffer);
            return 0;
        }
        Hit above, down;
        from = setY(self->pos, self->height + rise + 0.1f);
        near = add(from, scale(self->dir, 12.0f));
        probe(&above, from, near);
        if (above.hit) {
            release(buffer);
            return 0;
        }
        Vec beyond = near;
        probe(&down, beyond, add(near, yOffset(-1.0f)));
        if (!down.hit) {
            release(buffer);
            return 0;
        }
        Corner ends[2];
        ends[0].v = edge[0].v;
        ends[1].v = edge[2].v;
        Vec axis = unit(sub(ends[1].v, ends[0].v));
        foot = v4(setY(front.point, getY(ends[0].v)));
        point = foot;
        ends[0].v = add(ends[0].v, scale(axis, 2.5f));
        ends[1].v = sub(ends[1].v, scale(axis, 2.5f));
        for (s32 i = 0; i < 2; i++) {
            Hit side;
            V4 origin = v4(add(vec(foot), up()));
            /* matching device: keep the start in a vector register and make a separate copy for later. */
            asm("" : "=r"(near) : "0"(origin), "j"(origin));
            probe(&side, vec(origin), add(add(ends[i].v, lane(lane(up()))), scale(unit(sub(ends[i].v, ends[1 - i].v)), 4.0f)));
            if (side.hit) {
                Vec p = setW(side.point, 1.0f);
                ends[i].v = setW(add(setY(p, getY(ends[i].v)), scale(unit(sub(near, p)), 4.0f)), 1.0f);
            }
        }
        f32 len = length(sub(ends[1].v, ends[0].v));
        f32 t = dot(axis, sub(vec(foot), ends[0].v)) / len;
        if (t > 1.0f)
            point = v4(ends[1].v);
        else if (t < 0.0f)
            point = v4(ends[0].v);
        self->target = vec(point);
        self->surface = front.normal;
        release(buffer);
        return 2;
    } else {
        Hit down, wall, side;
        from = add(vec(foot), scale(self->dir, 4.0f));
        probe(&down, from, addKeep(from, yOffset(-20.0f)));
        if (down.hit)
            return 0;
        /* matching device: reserve the register of the lower point early. */
        asm volatile("" : "=r"(near));
        near = setY(self->pos, self->height - 1.0f);
        Vec beyond = add(near, scale(self->dir, 4.0f));
        probe(&wall, beyond, near);
        if (!wall.hit)
            return 0;
        Vec normal = wall.normal;
        lowFoot = setW(wall.point, 1.0f);
        if (__builtin_fabsf(dot(normal, up())) > 0.01f)
            return 0;
        NearWalls_construct(&buffer, lowFoot, 0, 0, 1, 5.0f);
        NearWalls_getFacingQuad(edge, &buffer, normal, lowFoot);
        Corner ends[2];
        ends[0].v = setY(edge[0].v, self->height);
        ends[1].v = setY(edge[2].v, self->height);
        Vec axis = unit(sub(ends[1].v, ends[0].v));
        ends[0].v = add(ends[0].v, scale(axis, 2.5f));
        ends[1].v = sub(ends[1].v, scale(axis, 2.5f));
        lowPoint = setY(lowFoot, self->height);
        f32 len = length(sub(ends[1].v, ends[0].v));
        f32 t = dot(axis, sub(lowPoint, ends[0].v)) / len;
        if (t > 1.0f)
            lowPoint = ends[1].v;
        else if (t < 0.0f)
            lowPoint = ends[0].v;
        else
            lowPoint = setW(interpolate(ends[0].v, ends[1].v, t), 1.0f);
        for (s32 i = 0; i < 2; i++) {
            start = sub(add(lowPoint, up()), scale(normal, 0.1f));
            to = sub(add(add(ends[i].v, up()), scale(unit(sub(ends[i].v, ends[1 - i].v)), 4.0f)), scale(normal, 0.1f));
            probe(&side, start, to);
            if (side.hit) {
                Vec p = setW(side.point, 1.0f);
                Vec dir = unit(sub(ends[i].v, ends[1 - i].v));
                ends[i].v = interpolate(lowPoint, add(ends[i].v, scale(dir, 4.0f)), getW(side.point));
                ends[i].v = add(setW(ends[i].v, 1.0f), scale(unit(sub(start, p)), 5.0f));
            }
            start = sub(add(lowPoint, normal), scale(up(), 3.0f));
            to = add(sub(add(ends[i].v, normal), scale(up(), 3.0f)), scale(unit(sub(ends[i].v, ends[1 - i].v)), 4.0f));
            probe(&side, start, to);
            if (side.hit) {
                Vec p = setW(side.point, 1.0f);
                Vec dir = unit(sub(ends[i].v, ends[1 - i].v));
                ends[i].v = interpolate(lowPoint, add(ends[i].v, scale(dir, 4.0f)), getW(side.point));
                ends[i].v = add(setW(ends[i].v, 1.0f), scale(unit(sub(start, p)), 5.0f));
            }
        }
        if (dot(self->normal, up()) < 0.999f) {
            release(buffer);
            return 0;
        }
        len = length(sub(ends[1].v, ends[0].v));
        if (dot(axis, sub(ends[1].v, ends[0].v)) < 0.0f) {
            release(buffer);
            return 0;
        }
        t = dot(axis, sub(lowPoint, ends[0].v)) / len;
        if (t > 1.0f)
            lowPoint = ends[1].v;
        else if (t < 0.0f)
            lowPoint = ends[0].v;
        else
            lowPoint = setW(interpolate(ends[0].v, ends[1].v, t), 1.0f);
        self->surface = normal;
        self->target = lowPoint;
        from = add(add(lowPoint, normal), up());
        probe(&side, from, addKeep(from, yOffset(-20.0f)));
        if (side.hit) {
            release(buffer);
            return 0;
        }
        release(buffer);
        return 1;
    }
}
