/* Two ribbons made of a pair of textured triangle strips, turned towards the camera. */
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

namespace {
struct Matrix { s128 x, y, z, pos; };
struct Context { s32 pad; void *camera; };
/* Fields inferred from the interpolation, the texture coordinates and the colour unpacking. */
struct Strip {
    s128 start, end;
    f32 u, du;
    u8 pad28[8];
    s32 rgba, pad34;
    f32 width;
    s32 count;
};
}

extern "C" {
extern Context *D_0064943C;
void Matrix_construct(Matrix *);
void *I3dPreparedCamera_getWorldToView(void *);
Matrix *Matrix_invert(Matrix *, void *);
f32 Vector_dot(s128, s128);
s128 *dmaPacket_addColoredTriangleStrip(s128 *, Matrix *, s32, s128 *, s128 *, s128 *, s32);
}

static inline s128 add(s128 a, s128 b)
{
    Vec v = (Vec)a;
    return (s128)__builtin_mips5900_vadd(15, v, (Vec)b, v);
}

static inline s128 sub(s128 a, s128 b)
{
    Vec v = (Vec)a;
    return (s128)__builtin_mips5900_vsub(15, v, (Vec)b, v);
}

static inline s128 scale(s128 a, f32 s)
{
    Vec v = (Vec)a;
    return (s128)__builtin_mips5900_vmulf(15, v, s, v);
}

static inline s128 cross(s128 p, s128 q)
{
    Vec a = (Vec)p, b = (Vec)q;
    Vec v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    v = __builtin_mips5900_vmulbc(8, unit, unit, 1, v);
    return (s128)v;
}

static inline s128 normalize(s128 q)
{
    Vec v = (Vec)q;
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return (s128)d;
}

static inline void identity(Matrix &m)
{
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    m.pos = w;
    m.y = y;
    m.x = x;
    m.z = m2c_ee_prot3w(x);
}

/* The vector with its W lane replaced. */
static inline s128 withW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

/* The positions, texture coordinates and colours all go to the scratchpad. */
static inline void set(s128 *to, s128 v) { *to = v; }

static inline f32 absolute(f32 v)
{
    /* matching device: take the absolute value in the register that was loaded. */
    asm("abs.s %0,%0" : "+f"(v));
    return v;
}

/* matching device: each packet quadword joins two 64-bit values in a fresh register. */
static inline s128 word(u64 lo, u64 hi)
{
    s128 q;
    asm volatile("pcpyld %0,%1,%2" : "=r"(q) : "r"(hi), "r"(lo));
    return q;
}

/* A tag for two quadwords, a register list header and one register write. */
static inline s128 *state(s128 *packet, u64 reg, u64 value)
{
    packet[0] = word(0x10000002, 0x5000000211000000ULL);
    packet[1] = word(0x1000000000008001ULL, 0xE);
    packet[2] = word(value, reg);
    return packet + 3;
}

/* Draws a ribbon from start to end that begins as a point. Each half is one triangle strip: the outer edge is transparent
 * and the centre line has the full colour, except at both ends. */
extern "C" s128 *LaserSight_drawGlow(s128 *packet, const Strip *p)
{
    s128 *left = (s128 *)0x70000000;
    s128 *right = (s128 *)0x70000800;
    s128 *tex = (s128 *)0x70001000;
    s128 *colors = (s128 *)0x70001800;
    Matrix model;
    Matrix_construct(&model);
    void *camera = I3dPreparedCamera_getWorldToView(D_0064943C->camera);
    Matrix view;
    Matrix_construct(&view);
    identity(model);
    s32 c = p->rgba;
    f32 r = c & 255;
    f32 g = (c >> 8) & 255;
    f32 b = (c >> 16) & 255;
    f32 a = (c >> 24) & 255;
    f32 k = 0.0039215684f;
    r *= k;
    g *= k;
    b *= k;
    a *= k * 0.25f;
    s128 color = m2c_ee_vec4_bits(r, g, b, a);
    Matrix_invert(&view, camera);

    s128 delta = sub(p->start, p->end);
    f32 length = __builtin_sqrtf(Vector_dot(delta, delta));
    f32 v = length * 0.01f <? 1.0f;
    v *= 0.5f;
    f32 u = __builtin_fabsf(p->u);
    f32 width = p->width * 10.0f;
    f32 du = __builtin_fabsf(p->du);
    s128 eye = sub(p->start, view.pos);
    s128 dir = sub(p->end, p->start);
    s128 axis = cross(eye, dir);
    axis = normalize(axis);
    s128 side = scale(axis, width);

    set(left, p->start);
    set(left + 1, p->start);
    set(right, p->start);
    set(right + 1, p->start);
    s128 uv0 = m2c_ee_vec4_bits(u, 0.0f, 1.0f, 0.0f);
    set(tex, uv0);
    set(tex + 1, uv0);
    set(colors, withW(color, 0.0f));
    set(colors + 1, withW(color, 0.0f));
    left += 2;
    right += 2;
    tex += 2;
    colors += 2;
    s32 count = 2;

    for (s32 i = 1; i < p->count - 1; ++i) {
        f32 t = (f32)i / (p->count - 1);
        s128 point = add(scale(p->start, 1.0f - t), scale(p->end, t));
        set(left, add(point, side));
        set(left + 1, point);
        set(right, sub(point, side));
        set(right + 1, point);
        s128 uv1 = m2c_ee_vec4_bits(u + du * t, v * t, 1.0f, 0.0f);
        set(tex, uv1);
        set(tex + 1, uv1);
        set(colors, withW(color, 0.0f));
        set(colors + 1, color);
        left += 2;
        right += 2;
        tex += 2;
        colors += 2;
        count += 2;
    }

    set(left, add(p->end, side));
    set(left + 1, p->end);
    set(right, sub(p->end, side));
    set(right + 1, p->end);
    s128 uv2 = m2c_ee_vec4_bits(du, v, 1.0f, 0.0f);
    set(tex, uv2);
    set(tex + 1, uv2);
    set(colors, withW(color, 0.0f));
    set(colors + 1, withW(color, 0.0f));
    count += 2;

    packet = dmaPacket_addColoredTriangleStrip(packet, &model, count, (s128 *)0x70001000, (s128 *)0x70001800, (s128 *)0x70000000, 0);
    return dmaPacket_addColoredTriangleStrip(packet, &model, count, (s128 *)0x70001000, (s128 *)0x70001800, (s128 *)0x70000800, 0);
}

/* The same ribbon at full width from the start, drawn with TEST_1 = 0x53001 and ALPHA_1 = 0x8000000048. */
extern "C" s128 *LaserSight_drawLine(s128 *packet, const Strip *p)
{
    s128 *left = (s128 *)0x70000000;
    s128 *right = (s128 *)0x70000800;
    s128 *tex = (s128 *)0x70001000;
    s128 *colors = (s128 *)0x70001800;
    void *input = D_0064943C->camera;
    f32 u = absolute(p->u);
    f32 du = absolute(p->du);
    void *camera = I3dPreparedCamera_getWorldToView(input);
    Matrix view, model;
    Matrix_construct(&view);
    Matrix_construct(&model);
    s32 c = p->rgba;
    f32 r = c & 255;
    f32 g = (c >> 8) & 255;
    f32 b = (c >> 16) & 255;
    f32 a = (c >> 24) & 255;
    f32 k = 0.0039215684f;
    r *= k;
    g *= k;
    b *= k;
    a *= k;
    s128 color = m2c_ee_vec4_bits(r, g, b, a);
    Matrix_invert(&view, camera);
    identity(model);

    s128 delta = sub(p->start, p->end);
    f32 length = __builtin_sqrtf(Vector_dot(delta, delta));
    f32 v = length * 0.01f <? 1.0f;
    v *= 0.5f;
    f32 width = p->width;
    s128 eye = sub(p->start, view.pos);
    s128 dir = sub(p->end, p->start);
    s128 axis = cross(eye, dir);
    axis = normalize(axis);
    s128 side = scale(axis, width);

    set(left, add(p->start, side));
    set(left + 1, p->start);
    set(right, sub(p->start, side));
    set(right + 1, p->start);
    s128 uv0 = m2c_ee_vec4_bits(u, 0.0f, 1.0f, 0.0f);
    set(tex, uv0);
    set(tex + 1, uv0);
    set(colors, withW(color, 0.0f));
    set(colors + 1, withW(color, 0.0f));
    left += 2;
    right += 2;
    tex += 2;
    colors += 2;
    s32 count = 2;

    for (s32 i = 1; i < p->count - 1; ++i) {
        f32 t = (f32)i / (p->count - 1);
        s128 point = add(scale(p->start, 1.0f - t), scale(p->end, t));
        set(left, add(point, side));
        set(left + 1, point);
        set(right, sub(point, side));
        set(right + 1, point);
        s128 uv1 = m2c_ee_vec4_bits(u + du * t, v * t, 1.0f, 0.0f);
        set(tex, uv1);
        set(tex + 1, uv1);
        set(colors, withW(color, 0.0f));
        set(colors + 1, color);
        left += 2;
        right += 2;
        tex += 2;
        colors += 2;
        count += 2;
    }

    set(left, add(p->end, side));
    set(left + 1, p->end);
    set(right, sub(p->end, side));
    set(right + 1, p->end);
    s128 uv2 = m2c_ee_vec4_bits(du, v, 1.0f, 0.0f);
    set(tex, uv2);
    set(tex + 1, uv2);
    set(colors, withW(color, 0.0f));
    set(colors + 1, withW(color, 0.0f));
    count += 2;

    packet = state(packet, 0x42, 0x8000000048ULL);
    packet = state(packet, 0x47, 0x53001);
    packet = dmaPacket_addColoredTriangleStrip(packet, &model, count, (s128 *)0x70001000, (s128 *)0x70001800, (s128 *)0x70000000, 0);
    return dmaPacket_addColoredTriangleStrip(packet, &model, count, (s128 *)0x70001000, (s128 *)0x70001800, (s128 *)0x70000800, 0);
}
