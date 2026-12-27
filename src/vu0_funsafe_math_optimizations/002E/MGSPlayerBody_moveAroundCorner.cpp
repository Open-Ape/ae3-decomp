/* Moves the owner around the corner between two edges. The second edge is built from the faces found ahead, and the
   position and facing are blended between the nearest ends of both edges. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and the VU0 constant vector.
   -funsafe-math-optimizations turns 1 / sqrt into the single rsqrt.s of the original. */
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

/* Layout inferred from the loads and the neighbouring functions. */
struct State {
    u8 pad0[0x210];
    Vec pos;         /* 0x210 */
    Vec dir;         /* 0x220 */
    u8 pad230[0x110];
    Vec surface;     /* 0x340 */
    u8 pad350[0x3A4];
    u32 flags;       /* 0x6F4 */
    u8 pad6F8[0x40];
    f32 height;      /* 0x738 */
#ifdef VERSION_SCPS_15096
    u8 pad73C[0x30];
#else
    u8 pad73C[0x38];
#endif
    s32 filter;      /* US 0x774, JP 0x76C */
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

/* matching device: vectors that stay in general registers, or are stored from them, are written as s128. */
extern "C" {
void NearWalls_construct(Buffer *out, Vec pos, s32 filter, s32, s32, f32 radius);
void NearWalls_getFacingQuad(Corner *out, Buffer *buffer, s128 dir, Vec pos);
f32 Vector_dot(Vec, Vec); /* dot product */
void MGSPlayerBody_moveAroundCorner(State *self, s128 start, s128 end, s128 pos, s128 dir);
}

static inline bool less(f32 a, f32 b) { return a < b; }
static inline s128 &bits(Vec &v) { return *(s128 *)&v; }
static inline Vec vec(s128 v) { return (Vec)v; }

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

static inline Vec unit(Vec v)
{
    /* matching device: one variable holds the squared length and then the unit vector. */
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec unitInPlace(Vec v)
{
    /* matching device: the same operation with the result in the register of the input. */
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline s128 setY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: the packed helper does not take a float in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline Vec setW(Vec v, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, (s128)v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(zw), (s128)v);
}

static inline f32 distanceSquared(Vec a, Vec b)
{
    Vec d = sub(a, b);
    return Vector_dot(d, d);
}

void MGSPlayerBody_moveAroundCorner(State *self, s128 start, s128 end, s128 pos, s128 dir)
{
    Corner quad[4];
    Corner ends[2]; /* of the edge ahead */
    Corner near[2]; /* nearest end of the current edge and of the edge ahead */
    Buffer buffer;

    Vec at = (Vec)pos;
    NearWalls_construct(&buffer, add(at, (Vec)dir), self->filter, 0, 0, 2.0f);
    NearWalls_getFacingQuad(quad, &buffer, dir, add(at, (Vec)dir));

    bits(ends[0].v) = setY(bits(quad[0].v), self->height);
    bits(ends[1].v) = setY(bits(quad[2].v), self->height);
    if (!(self->flags & 0x4000)) {
        ends[0].v = add(vec(bits(ends[0].v)), self->surface);
        ends[1].v = add(vec(bits(ends[1].v)), self->surface);
    }
    Vec along = unit(sub(ends[1].v, ends[0].v));
    ends[0].v = add(ends[0].v, scale(along, 2.5f));
    ends[1].v = sub(ends[1].v, scale(along, 2.5f));

    bits(near[0].v) = start;
    near[1].v = ends[0].v;
    f32 first = distanceSquared(self->pos, (Vec)start);
    if (less(distanceSquared(self->pos, (Vec)end), first))
        bits(near[0].v) = end;
    first = distanceSquared(self->pos, ends[0].v);
    if (less(distanceSquared(self->pos, ends[1].v), first))
        bits(near[1].v) = bits(ends[1].v);

    /* Progress from one edge to the other, 0 to 1. */
    f32 t = 1.0f / __builtin_sqrtf(distanceSquared(near[1].v, near[0].v));
    Vec from = near[0].v;
    Vec to = near[1].v;
    Vec line = unit(sub(to, from));
    /* matching device: hold the line in its own register and keep vf3 free. */
    asm("" : "+j"(line) : : "vf3");
    t *= dot(line, sub(self->pos, from));
    if (t > 1.0f)
        t = 1.0f;
    else
        t = t >? 0.0f;

    self->dir = unitInPlace(add(scale(self->surface, 1.0f - t), scale((Vec)dir, t)));
    self->pos = setW(add(scale(from, 1.0f - t), scale(to, t)), 1.0f);
    if (t > 0.7f)
        bits(self->surface) = dir;
    if (self->flags & 0x4000)
        self->dir = scale(self->dir, -1.0f);
    if (buffer.data)
        delete[] buffer.data;
}
