#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: use VU0 arithmetic and its constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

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

extern "C" {
void LineHit_constructAnyRadius(Hit *, Vec, Vec, s32, f32, s32, s32);
void NearWalls_construct(Buffer *, Vec, s32, s32, s32, f32);
s32 mgsPlayer_pushOutOfWalls(Vec *, Vec, Buffer *, Vec, f32, f32);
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

static inline Vec setW(Vec v, f32 w)
{
    /* matching device: interleave the new W with the original XYZ. */
    s128 t = m2c_ee_ppacw_bits(w, (s128)v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(t), (s128)v);
}

static inline Vec yOffset(f32 y)
{
    /* matching device: pack the Y offset in the second lane. */
    return (Vec)m2c_ee_vec4_bits(0, y, 0, 0);
}

static inline Vec blend(Vec from, Vec to)
{
    return setW(add(scale(from, 0.7f), scale(to, 0.3f)), 1.0f);
}

/* Keeps the player under the box out of walls, with a wider distance because of the box. */
extern "C" void MGSPlayerBody_collideInBox(State *s, u8 adjust)
{
    Buffer buffer;
    Hit hit;
    /* matching device: spill the normalized direction just past the adjusted point. */
    struct { Vec point; volatile Vec direction; } work;

    /* matching device: retain both reciprocal square root waits. */
    Vec length = products(s->delta, s->delta);
    __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, length, 1));
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, length, 1));
    work.direction = scale(s->delta, inv);

    Vec up = yOffset(8.0f);
    Vec pos = add(s->pos, s->delta);
    /* matching device: keep both copies of the start and reserve the saved quadword. */
    register Vec tmp asm("vf2") = add(pos, up);
    Vec start = tmp;
    asm("" : "+r"(start), "+j"(tmp) :: "s0");
    work.point = tmp;
    f32 radius = 7.0f;
    NearWalls_construct(&buffer, start, 0, 0, 0, radius);
    Vec direction = work.direction;
    Vec step = scale(direction, 8.0f);
    /* matching device: keep the unscaled direction live through the multiply. */
    asm("" : "+j"(step) : "j"(direction) : "vf2");
    LineHit_constructAnyRadius(&hit, start, add(start, step), 0, 0.0f, 0, 0);

    if (adjust && mgsPlayer_pushOutOfWalls(&work.point, s->delta, &buffer, s->normal, s->height, radius))
        s->delta = sub(blend(start, work.point), add(s->pos, up));
    if (buffer.data)
        delete[] buffer.data;
}
