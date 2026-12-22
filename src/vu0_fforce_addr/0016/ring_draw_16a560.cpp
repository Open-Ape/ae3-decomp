/* Draw a ring by stepping two edge points around the Y axis.
 * Field names and the meaning of the two color tracks are inferred. */
/* matching device: -mvu0-use-vf1-vf31 for the matrix products and
 * -fforce-addr for the scalar loads from the curve constants. */
#include "common.h"

namespace RingDraw {

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: pack pairs of floats in general registers. */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: the upper pair is packed separately before the final interleave. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: GetX returns the low word directly. The other lanes
 * pass through an integer register after the shuffle. */
static inline f32 GetX(v4si v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
/* matching device: extract the shuffled lane through an integer temporary. */
static inline f32 GetXu(v4si v)
{
    s32 i;
    __asm__("sll %0,%1,0" : "=r"(i) : "r"(v));
    union { s32 i; f32 f; } u;
    u.i = i;
    return u.f;
}
static inline f32 GetY(v4si v) { return GetXu(__builtin_mips5900_prot3w(v)); }
static inline f32 GetZ(v4si v)
{
    return GetXu((v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)(__int128_t)0));
}
static inline f32 GetW(v4si v)
{
    return GetXu(__builtin_mips5900_prot3w((v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)(__int128_t)0)));
}

struct Row { u128 q; };
struct Color {
    v4sf q;
    Color() {}
    Color(v4si v) : q((v4sf)v) {}
};

static inline u128 packed(v4sf v) { return (u128)v; }
static inline v4sf vectorOf(u128 v) { return (v4sf)v; }
struct Point { u128 q; };
struct Matrix {
    Row r[4];
};

struct Curve;
extern "C" {
/* matching device: Curve represents the callback and two flags of the easing record. */
f32 func_0049DAC0(Curve *c, f32 t, f32 base, f32 scale);
f32 func_0044C39C(v4sf v);
f32 func_0044C3A8(v4sf v);
f32 func_0044C3B8(v4sf v);
f32 func_0049E974(v4si v);
/* matching device: view the packed s128 return as four lanes so the color stores use v0 directly. */
v4si func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_00441F40(void *);
}

struct Curve {
    f32 (*fn)(f32);
    bool revT;
    bool revV;
    f32 Eval(f32 t, f32 base, f32 scale)
    {
        if (revT)
            t = 1.0f - t;
        f32 v = fn(t);
        f32 vv;
        if (revV)
            vv = 1.0f - v;
        else
            vv = v;
        return base + scale * vv;
    }
};

struct Tween {
    v4si from;
    v4si delta;
    Curve *curves;

    /* The first track extracts the base lanes inline. */
    v4si outerColor(f32 t)
    {
        f32 x = curves[0].Eval(t, GetX(from), func_0044C39C((v4sf)delta));
        f32 dy = func_0044C3A8((v4sf)delta);
        f32 y = func_0049DAC0(&curves[1], t, GetY(from), dy);
        f32 dz = func_0044C3B8((v4sf)delta);
        f32 z = func_0049DAC0(&curves[2], t, GetZ(from), dz);
        f32 dw = func_0049E974(delta);
        f32 w = func_0049DAC0(&curves[3], t, GetW(from), dw);
        return (v4si)func_0044BD3C(x, y, z, w);
    }
    /* The second uses the out-of-line lane getters. */
    v4si innerColor(f32 t)
    {
        f32 x = curves[0].Eval(t, GetX(from), func_0044C39C((v4sf)delta));
        f32 dy = func_0044C3A8((v4sf)delta);
        f32 y = func_0049DAC0(&curves[1], t, func_0044C3A8((v4sf)from), dy);
        f32 dz = func_0044C3B8((v4sf)delta);
        f32 z = func_0049DAC0(&curves[2], t, func_0044C3B8((v4sf)from), dz);
        f32 dw = func_0049E974(delta);
        f32 w = func_0049DAC0(&curves[3], t, func_0049E974(from), dw);
        return (v4si)func_0044BD3C(x, y, z, w);
    }
};

static inline void RotY(Matrix &m, f32 a)
{
    func_00441F40(&m);
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    v4si r0 = (v4si)MakeVec4(c, 0.0f, -s, 0.0f), r1 = (v4si)func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = (v4si)func_0044BD3C(s, 0.0f, c, 0.0f), r3 = (v4si)func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = (u128)r0;
    m.r[1].q = (u128)r1;
    m.r[2].q = (u128)r2;
    m.r[3].q = (u128)r3;
}

static inline v4sf point(const Matrix &m, v4sf v)
{
    v4sf t = __builtin_mips5900_vmulbc(15, vectorOf(m.r[0].q), v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, vectorOf(m.r[1].q), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, vectorOf(m.r[2].q), v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, vectorOf(m.r[3].q), v, 8, v);
}

struct Track {
    f32 start, delta;
    Curve *curve;
    f32 at(f32 t) { return curve->Eval(t, start, delta); }
};
struct Ring {
    u8 pad[4];
    f32 duration;
    u8 gap[12];
    f32 scale;
    u8 gap2[0x88];
    f32 u0, v0, u1, v1;
    u8 gap3[0x3c];
    Track radius;
    u8 gap4[0x18];
    Tween color, color2;
    Track outer, bottom, top;
};
struct Params { u8 pad[0x54]; f32 factor; };
struct Material {
    u8 pad[0x31b];
    u8 flag;
    u8 gap[8];
    s32 texture;
};
struct Model {
    u8 pad[0x50];
    Material material;
    u8 gap2[0xC0];
    u8 count;
};
struct Draw { Params *params; Model *model; };
/* matching device: word-sized addresses keep the position and color stores
 * independent of the renderer table lookup. */
struct Quad {
    s32 position;
    s32 texture;
    f32 *uv;
    s32 count;
    s32 color;
    s32 flag;
    f32 scale;
};
struct Renderer {
    void **vtable;
    u8 pad[0x114];
    s32 count;
};
extern "C" {
extern Renderer *D_0063D568;
/* matching device: use local layouts for the emitter, target and matrix pointer parameters. */
void func_00167794(Ring *, Matrix *, f32);
/* matching device: the same pointer layouts stand in for the blended frame types. */
void func_001670CC(Ring *, Draw *, Matrix *, f32);
}

extern "C" void func_0016A560(Ring *self, Draw *draw, f32 t)
{
    if (self->duration == 0.0f)
        return;
    Matrix local;
    func_00441F40(&local);
    func_00167794(self, &local, t);
    Color colors[4];
    Point points[4];
    Matrix step, world;
    f32 uv[4];
    Quad quad;
    colors[1] = colors[3] = Color(self->color.outerColor(t));
    /* matching device: volatile stores keep the temporary color and both copies. */
    {
        v4si r = self->color2.innerColor(t);
        Color tmp;
        *(volatile v4si *)&tmp = r;
        *(volatile v4si *)&colors[0] = r;
        *(volatile s128 *)&colors[2] = (s128)r;
    }
    f32 radius = self->radius.at(t) * self->scale;
    f32 secondRadius = self->outer.at(t) * self->scale;
    f32 bottom = self->bottom.at(t) * self->scale;
    f32 top = self->top.at(t) * self->scale;
    v4sf p = point(local, vectorOf(MakeVec4(0, bottom, radius, 1)));
    v4sf q = point(local, vectorOf(MakeVec4(0, top, secondRadius, 1)));
    Model *model = draw->model;
    Material *material = &model->material;
    /* matching device: retain the empty point constructor loop. */
    for (int i = 3; i-- != 0;) {}
    points[1].q = (u128)p;
    points[0].q = (u128)q;
    int count = model->count;
    f32 width = self->u1 - self->u0;
    f32 scale = -radius * draw->params->factor;
    f32 fraction = 0.0f;
    RotY(step, 6.2831855f / count);
    func_00441F40(&world);
    func_001670CC(self, draw, &world, t);
    for (int i = 0; i < count;) {
        points[3].q = packed(point(step, vectorOf(points[1].q)));
        uv[0] = self->u0 + width * fraction;
        /* matching device: read the renderer before evaluating the next fraction. */
        Renderer *renderer = *(Renderer *volatile *)&D_0063D568;
        /* matching device: keep the new fraction in f4 across the multiply. */
        register f32 next asm("$f4") = (f32)++i / count;
        fraction = next;
        points[2].q = packed(point(step, vectorOf(points[0].q)));
        /* matching device: give the product its own register until the add. */
        register f32 product asm("$f5") = width * next;
        uv[2] = self->u0 + product;
        void *fn = renderer->vtable;
        /* matching device: leave f0 available for both reads of the starting U. */
        register f32 v asm("$f1") = self->v0;
        uv[1] = v;
        quad.uv = uv;
        s32 texture = material->texture;
        /* matching device: retain the last V store before reading the byte flag. */
        *(volatile f32 *)&uv[3] = self->v1;
        s32 flag = material->flag;
        quad.position = (s32)points;
        quad.count = 4;
        quad.texture = texture;
        quad.color = (s32)colors;
        fn = ((void **)fn)[8];
        quad.scale = scale;
        quad.flag = flag;
        ((void (*)(Renderer *, Quad *, Matrix *))fn)(renderer, &quad, &world);
        renderer->count++;
        points[1] = points[3];
        points[0] = points[2];
    }
}

} // namespace RingDraw
