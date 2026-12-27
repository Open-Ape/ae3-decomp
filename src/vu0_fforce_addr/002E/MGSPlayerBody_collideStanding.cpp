#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -fforce-addr keeps the buffer address live for both calls. */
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

static inline Vec unit(Vec v)
{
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

static inline Vec yOffset(f32 y)
{
    /* matching device: pack the Y offset in the second lane. */
    return (Vec)m2c_ee_vec4_bits(0, y, 0, 0);
}

static inline Vec blend(Vec from, Vec to)
{
    return setW(add(scale(from, 0.7f), scale(to, 0.3f)), 1.0f);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getZ(Vec v)
{
    return getX((Vec)m2c_ee_pcpyud((s128)v, 0));
}

static inline bool moving(Vec v)
{
    bool result = false;
    if (getX(v) != 0.0f || getZ(v) != 0.0f)
        result = true;
    return result;
}

/* Keeps the standing or walking player out of walls by correcting the movement of this frame. */
extern "C" void MGSPlayerBody_collideStanding(State *s, u8 adjust)
{
    Hit hit;
    Buffer buffer;
    Vec point;

    /* matching device: hold the common query mask in s5 across both calls. */
    register s32 mask asm("s5") = 0;
    if (moving(s->delta)) {
        Vec v = s->delta;
        /* matching device: transfer the motion vector before packing the offset. */
        asm("" : "+j"(v));
        /* matching device: reuse the zero word in the vector and the scalar argument. */
        register f32 zero asm("t5") = 0.0f;
        f32 height;
        /* matching device: materialize 6.0f before loading the position. */
        asm("lui %0,0x40c0" : "=r"(height));
        /* matching device: keep the first height separate from the later offset. */
        asm("" : "+r"(height));
        /* matching device: load the position in vf3 after the offset constant. */
        register Vec pos asm("vf3");
        asm("lqc2 %0,%1" : "=j"(pos) : "m"(s->pos), "r"(height));
        /* matching device: start the vector operations with both inputs live. */
        asm("" : "+j"(v), "+j"(pos));
        Vec up = (Vec)m2c_ee_vec4_bits(zero, height, zero, zero);
        Vec end = add(pos, v);
        Vec from = add(pos, up);
        Vec to = add(end, up);
        Vec saved = from;
        Vec arg = from;
        /* matching device: copy the start twice before the reciprocal square root wait. */
        asm("" : "+r"(saved), "+r"(arg));
        Vec dir = unit(v);
        LineHit_constructAnyRadius(&hit, arg, add(to, scale(dir, 5.0f)), 0, zero, mask, 0);
        if (hit.hit) {
            Vec p = setW(hit.point, 1.0f);
            Vec back = scale(unit(sub(saved, p)), 5.1f);
            s->delta = sub(add(p, back), add(s->pos, up));
        }
    }

    Vec up = yOffset(6.0f);
    /* matching device: reuse vf1 for the motion and then the elevated start. */
    register Vec delta asm("vf1") = s->delta;
    register Vec start asm("vf1") = add(add(s->pos, delta), up);
    Vec saved = start;
    /* matching device: save a copy across the call while retaining the vector for the store. */
    asm("" : "+r"(saved), "+j"(start));
    Vec arg = start;
    /* matching device: pass the second copy with the same mask as the first query. */
    asm("" : "+r"(arg) : "r"(mask));
    point = start;
    f32 radius = 5.0f;
    NearWalls_construct(&buffer, arg, 0, mask, 0, radius);

    if (adjust && mgsPlayer_pushOutOfWalls(&point, s->delta, &buffer, s->normal, s->height, radius))
        s->delta = sub(blend(saved, point), add(s->pos, up));
    if (buffer.data)
        delete[] buffer.data;
}
