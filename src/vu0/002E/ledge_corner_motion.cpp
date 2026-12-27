/* Project the actor onto the ledge and test each end for a corner or obstruction. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: use VU0 arithmetic and its constant vector. */
typedef float V4 __attribute__((vector_size(16)));
register V4 vz asm("vf0");

typedef s128 Vec;

/* Layout inferred from the segment queries and motion updates. */
struct State {
    u8 pad0[0x210];
    Vec pos, dir, delta;
    u8 pad240[0x100];
    Vec surface;
    u8 pad350[0x3A4];
    u32 flags;
    u8 pad6F8[0x40];
    f32 height;
#ifdef VERSION_SCPS_15096
    u8 pad73C[0x30];
#else
    u8 pad73C[0x1C];
    u8 active;
    u8 pad759[0x1B];
#endif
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
/* matching device: the end points are passed as 128-bit integers. */
void LineHit_constructAnyRadius(Hit *, Vec, Vec, f32, s32, s32, s32);
void NearWalls_construct(Buffer *, V4, s32, s32, s32, f32);
/* matching device: pass the corner array and packed vectors in the same registers as the vector rows. */
void NearWalls_getFacingQuad(Corner *, Buffer *, Vec, Vec);
f32 Vector_dot(V4, V4);
/* matching device: the caller passes excess travel in f12. The five-argument definition ignores it. */
void MGSPlayerBody_moveAroundCorner(State *, Vec, Vec, Vec, Vec, f32);
void MGSPlayerBody_moveAlongWallOrLedge(State *, bool);
}

/* matching device: the two views keep packed copies in general registers between VU operations. */
static inline V4 v4(Vec v) { return *(V4 *)&v; }
static inline Vec vec(V4 v) { Vec r; *(V4 *)&r = v; return r; }
static inline Vec add(Vec a, Vec b) { V4 d = __builtin_mips5900_vadd(15, v4(a), v4(b), v4(a)); return vec(d); }
static inline Vec sub(Vec a, Vec b) { V4 d = __builtin_mips5900_vsub(15, v4(a), v4(b), v4(a)); return vec(d); }
static inline Vec scale(Vec a, f32 s) { V4 d = __builtin_mips5900_vmulf(15, v4(a), s, v4(a)); return vec(d); }
static inline Vec stop(Vec v) { V4 d = __builtin_mips5900_vmulbc(15, v4(v), vz, 1, v4(v)); return vec(d); }
static inline Vec yOffset(f32 y) { return m2c_ee_vec4_bits(0, y, 0, 0); }

static inline Vec inVU(Vec v)
{
    V4 d = v4(v);
    /* matching device: keep the value in a vector register. */
    asm("" : "+j"(d));
    return vec(d);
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
    /* matching device: write XZW before supplying the remaining lane. */
    V4 y;
    y = __builtin_mips5900_vsub(13, vz, vz, y);
    y = __builtin_mips5900_vaddbc(2, vz, vz, 8, y);
    return vec(y);
}

static inline Vec zero()
{
    V4 z = __builtin_mips5900_vsub(15, vz, vz, vz);
    return vec(z);
}

static inline Vec setY(Vec v, f32 y)
{
    s128 xy;
    /* matching device: put Y beside X and retain the high pair. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"((s128)v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline Vec setW(Vec v, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, (s128)v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), v);
}

static inline Vec project(Vec base, Vec axis, Vec point)
{
    return setW(add(base, scale(axis, dot(axis, sub(point, base)))), 1.0f);
}

static inline f32 length(Vec d) { return __builtin_sqrtf(Vector_dot(v4(d), v4(d))); }

void MGSPlayerBody_moveAlongWallOrLedge(State *self, bool)
{
    Corner quad[4];
    Corner ends[2], contacts[2], normals[2];
    f32 cosine[2];
    Hit hit;
    Buffer buffer;
    Hit side, wall, floor;
    Vec from, to;
    s32 corners = 0; /* Bit i indicates a turn at end i. */

    /* matching device: keep the offset vector-typed so the contact correction can reload it directly. */
    V4 offset = (V4)yOffset(-4.0f);
    if (!(self->flags & 0x4000))
        offset = (V4)yOffset(6.0f);
    /* The reciprocal square root and wait are retained even though the result is unused. */
    unit(self->delta);
    Vec center = add(setY(add(self->pos, self->delta), self->height), vec(offset));
    Vec at = center;
    Vec inner = sub(center, scale(self->surface, 8.0f));
    Vec outer = add(center, scale(self->surface, 8.0f));
    LineHit_constructAnyRadius(&hit, outer, inner, 0.0f, self->filter, 0, 0);
    if (!hit.hit) {
#ifndef VERSION_SCPS_15096
        self->active = 0;
#endif
        self->delta = stop(self->delta);
        return;
    }
    NearWalls_construct(&buffer, v4(add(at, scale(self->surface, 3.0f))), self->filter, 0, 1, 6.0f);
    if (!buffer.count) {
        self->delta = stop(self->delta);
        if (buffer.data)
            delete[] buffer.data;
        return;
    }
    Buffer *list;
    /* matching device: finish packing the first pair before the surface load. */
    Vec pair = m2c_ee_ppacw_bits(1.0f, hit.point);
    asm("" : "+r"(pair));
    /* matching device: the third argument is loaded only after the first pair is packed. */
    asm("" : "+m"(self->surface) : "r"(pair));
    register Vec surface asm("$6") = self->surface;
    asm("" : "+r"(surface));
    /* matching device: keep the surface load ahead of the rotation. */
    asm("prot3w %0,%1" : "=r"(pair) : "r"(pair), "r"(surface));
    Vec contact = m2c_ee_pcpyld(pair, hit.point);
    /* matching device: copy the list after packing and leave a0 for the call delay slot. */
    asm("daddu %0,%1,$0" : "=r"(list) : "r"(&buffer), "r"(contact), "r"(surface) : "$4");
    NearWalls_getFacingQuad(quad, list, surface, contact);
    ends[0].v = setY(quad[0].v, self->height);
    ends[1].v = setY(quad[2].v, self->height);
    if (!(self->flags & 0x4000)) {
        ends[0].v = add(ends[0].v, self->surface);
        ends[1].v = add(ends[1].v, self->surface);
        offset = (V4)add(yOffset(5.0f), self->surface);
    }
    Vec axis = unit(sub(ends[1].v, ends[0].v));
    ends[0].v = add(ends[0].v, scale(axis, 2.5f));
    ends[1].v = sub(ends[1].v, scale(axis, 2.5f));
    Vec foot = project(ends[0].v, axis, center);

    for (s32 i = 0; i < 2; i++) {
        to = vec(offset);
        from = add(setY(foot, self->height), to);
        to = add(add(setY(ends[i].v, self->height), scale(unit(sub(ends[i].v, ends[1 - i].v)), 5.0f)), to);
        LineHit_constructAnyRadius(&side, from, to, 0.0f, self->filter, 0, 0);
        if (side.hit) {
            contacts[i].v = setW(side.point, 1.0f);
            normals[i].v = side.normal;
            cosine[i] = dot(self->surface, normals[i].v);
            if (cosine[i] >= 0.7071f)
                corners |= 1 << i;
            else {
                ends[i].v = setW(add(setY(inVU(sub(contacts[i].v, vec(offset))), getY(ends[i].v)),
                                     scale(unit(sub(from, contacts[i].v)), 5.0f)), 1.0f);
            }
        } else {
            Vec below = to;
            to = sub(below, inVU(scale(self->surface, 10.0f)));
            LineHit_constructAnyRadius(&wall, below, to, 0.0f, self->filter, 0, 0);
            if (wall.hit && dot(self->surface, wall.normal) <= 0.99f) {
                contacts[i].v = setW(wall.point, 1.0f);
                if (length(sub(below, contacts[i].v)) < 5.0f) {
                    normals[i].v = wall.normal;
                    cosine[i] = dot(self->surface, normals[i].v);
                    if (cosine[i] != 1.0f && cosine[i] >= 0.7071f)
                        corners |= 1 << i;
                }
            }
        }

        /* Check the wall and floor before allowing motion beyond this end. */
        if (self->flags & 0x4000) {
            Vec outward = unit(sub(ends[i].v, ends[1 - i].v));
            from = sub(setY(foot, self->height + 1.0f), scale(self->surface, 0.5f));
            to = sub(add(setY(ends[i].v, self->height + 1.0f), scale(outward, 5.0f)), scale(self->surface, 0.5f));
            LineHit_constructAnyRadius(&wall, from, to, 0.0f, self->filter, 0, 0);
            if (wall.hit)
                ends[i].v = add(setW(add(setY(wall.point, getY(ends[i].v)),
                                         scale(unit(sub(from, wall.point)), 5.0f)), 1.0f),
                                scale(self->surface, 0.5f));
            from = sub(add(setY(foot, self->height + 1.0f), scale(outward, 4.0f)), scale(self->surface, 0.5f));
            to = sub(from, scale(up(), 2.0f));
            LineHit_constructAnyRadius(&floor, from, to, 0.0f, self->filter, 0, 0);
            u8 supported = floor.hit;
            if (supported && dot(floor.normal, up()) < 0.9999f)
                supported = 0;
            if (dot(unit(self->delta), outward) < 0.999f)
                supported = 1;
            if (!supported) {
                self->delta = stop(self->delta);
                at = add(setY(self->pos, self->height), vec(offset));
                foot = project(ends[0].v, axis, at);
                ends[i].v = setY(foot, getY(ends[i].v));
                ends[i].v = setW(ends[i].v, 1.0f);
            }
        }
    }

    f32 len = length(sub(ends[1].v, ends[0].v));
    f32 t = dot(axis, sub(at, ends[0].v)) / len;
    if (t > 1.0f) {
        if (corners & 2) {
            MGSPlayerBody_moveAroundCorner(self, ends[1].v, ends[0].v, contacts[1].v, normals[1].v,
                          (t - 1.0f) * len / cosine[1]);
        } else {
            self->pos = setY(ends[1].v, self->height);
            self->delta = stop(self->delta);
        }
    } else if (t < 0.0f) {
        if (corners & 1) {
            MGSPlayerBody_moveAroundCorner(self, ends[0].v, ends[1].v, contacts[0].v, normals[0].v,
                          -t * len / cosine[0]);
        } else {
            self->pos = setY(ends[0].v, self->height);
            self->delta = stop(self->delta);
        }
    } else {
        self->pos = setY(add(scale(ends[0].v, 1.0f - t), scale(ends[1].v, t)), self->height);
        self->dir = self->surface;
        if (self->flags & 0x4000)
            self->dir = sub(zero(), self->surface);
        self->delta = stop(self->delta);
        self->pos = setW(self->pos, 1.0f);
    }
    if (buffer.data)
        delete[] buffer.data;
}
