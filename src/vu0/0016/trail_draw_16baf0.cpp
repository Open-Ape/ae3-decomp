/* Draw a trail from a circular buffer of sample pairs. Names are inferred. */
/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"

namespace TrailDraw {

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: interleave two scalar lanes in a general register. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: interleave two scalar lanes in a general register. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw(zw, xy));
}
static inline u128 packPoint(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack z,w before x,y with the EE instruction. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    /* matching device: second half of the same pack. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

static inline f32 GetX(v4si v)
{
    f32 f;
    /* matching device: extract the low word in a general register. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 GetXu(v4si v)
{
    s32 i;
    /* matching device: extract the low word in a general register. */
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

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 o) { q = o; }
    Vec4 &operator=(const Vec4 &o) { q = o.q; return *this; }
    const v4sf &v() const { return *(const v4sf *)this; }
};

struct Matrix {
    struct { u128 q; } r[4];
};

struct Curve;
extern "C" {
/* matching device: Curve has the callback and inversion flags of the easing record. */
f32 func_0049DAC0(Curve *c, f32 t, f32 base, f32 scale);
f32 func_0044C39C(v4sf v);
f32 func_0044C3A8(v4sf v);
f32 func_0044C3B8(v4sf v);
f32 func_0049E974(v4si v);
/* matching device: treat the s128 return as an unsigned packed vector. */
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
/* matching device: use a matrix pointer for the four-row inputs and result. */
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00441F40(void *);
}

struct Curve {
    f32 (*fn)(f32);
    u8 revT;
    u8 revV;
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
};

/* matching device: inline both rotations into the edge calculations. */
static inline void RotZ(Matrix &, f32) __attribute__((always_inline));
static inline void RotZ(Matrix &m, f32 a)
{
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f);
    u128 r1 = func_0044BD3C(-s, c, 0.0f, 0.0f);
    u128 r2 = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
}
static inline v4sf point(const Matrix &m, v4sf v)
{
    v4sf t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), v, 8, v);
}

struct Track {
    f32 start, delta;
    Curve *curve;
    f32 at(f32 t) { return curve->Eval(t, start, delta); }
};
/* matching device: use the homogeneous VU constant. */
register v4sf vz asm("vf0");
static inline v4sf cross(v4sf a, v4sf b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

struct Trail {
    u8 pad[0x14];
    f32 scale;
    u8 gap[0x88];
    f32 u0, v0, u1, v1;
    u8 gap2[0x3C];
    Track width;
    u8 gap3[0xC];
    Track angle;
    Tween color, color2;
    s32 length;
    u8 limit, index;
    u8 gap4[3];
    u8 steps;
    Vec4 *points;
};
struct Params { u8 pad[0x54]; f32 factor; };
struct Model {
    u8 pad[0x36B];
    u8 flag;
    u8 gap[8];
    s32 texture;
};
struct Draw {
    Params *params;
    Model *model;
    s32 unused;
    f32 scale;
    Matrix transform;
};
struct Quad {
    Vec4 *position;
    s32 texture;
    f32 *uv;
    s32 count;
    Vec4 *color;
    s32 flag;
    f32 scale;
    Quad(Vec4 *p, s32 t, f32 *u, s32 n, Vec4 *c, s32 f, f32 k)
    {
        uv = u;
        position = p;
        texture = t;
        count = n;
        flag = f;
        color = c;
        scale = k;
    }
};
struct Renderer {
    typedef void (*Submit)(Renderer *, Quad *, Matrix *);
    Submit *vtable;
    u8 pad[0x6C];
    Vec4 axis;
    u8 gap[0x98];
    s32 count;
};
extern "C" {
extern Renderer *D_0063D568;
/* matching device: use the packed integer view of the vector result and the local trail layouts. */
u128 func_001673F8(Trail *, Draw *, f32);
/* matching device: use the local trail layout for the emitter and its rotation matrix. */
void func_00167618(Trail *, Matrix *, f32);
/* matching device: Matrix holds the four packed rows written by the constructor. */
void func_0044D264(Matrix *, u128, u128, u128, u128);
}
static inline v4sf sub(v4sf a, v4sf b) { v4sf o; return __builtin_mips5900_vsub(15,a,b,o); }
static inline v4sf add(v4sf a, v4sf b) { v4sf o; return __builtin_mips5900_vadd(15,a,b,o); }
static inline v4sf mul(v4sf a, f32 k) { v4sf o; return __builtin_mips5900_vmulf(15,a,k,o); }
/* matching device: keep the two edge calculations inside the sampling loops. */
static inline v4sf side(u128, u128, u128 &, u128) __attribute__((always_inline));
static inline v4sf side(u128 pos, u128 params, u128 &prev, u128 axis)
{
    v4sf delta = sub(F(prev), F(pos));
    v4sf d = __builtin_mips5900_vmul(15, delta, delta, delta);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    f32 width;
    /* matching device: lane 0 as a float; the unused d input keeps this read after the reciprocal root. */
    asm("sll %0,%1,0" : "=r"(width) : "r"(params), "j"(d));
    d = __builtin_mips5900_vmulf(15, delta, inv, d);
    prev = pos;
    u128 v = Q(mul(cross(d, F(axis)), width));
    Matrix m;
    func_00441F40(&m);
    RotZ(m, GetX(__builtin_mips5900_prot3w((v4si)params)));
    return point(m, F(v));
}
#define EDGE(LO, HI) \
    if (fixed) { \
        LO.q = self->points[index].q; \
        HI.q = self->points[index + 1].q; \
    } else { \
        u128 pos = self->points[index].q; \
        u128 params = self->points[index + 1].q; \
        v4sf offset = side(pos, params, prev, axis); \
        LO.q = Q(sub(F(pos), offset)); \
        HI.q = Q(add(F(pos), offset)); \
    }
/* The two curve bases are local statics, built on first use. */
struct Spline : Matrix {
    Spline()
    {
        func_0044D264(this, MakeVec4(-0.5f, 1.5f, -1.5f, 0.5f), MakeVec4(1, -2.5f, 2, -0.5f),
                      MakeVec4(-0.5f, 0, 0.5f, 0), MakeVec4(0, 1, 0, 0));
    }
};
struct SplineEnd : Matrix {
    SplineEnd()
    {
        func_0044D264(this, MakeVec4(0, 0, 0, 0), MakeVec4(0.5f, -1, 0.5f, 0),
                      MakeVec4(-0.5f, 0, 0.5f, 0), MakeVec4(0, 1, 0, 0));
    }
};
/* matching device: the caller forwards time in f12 and passes the draw
 * context by address. Use a reference for the guard and spill order. */
extern "C" void func_0016BAF0(Trail *self, Draw &draw_, bool fixed, f32 t)
{
    Draw *draw = &draw_;
    static Spline spline;
    static SplineEnd last;
    Matrix world = draw->transform;
    world.r[3].q = func_001673F8(self, draw, t);
    /* The buffer holds two vectors per sample. In fixed mode both are
     * endpoints. Otherwise they hold the center and the width/angle pair. */
    s32 index = self->index * 2;
    f32 radius = self->width.curve->Eval(t, self->width.start, self->width.delta) * self->scale * 0.5f;
    if (fixed) {
        Matrix local;
        func_00441F40(&local);
        func_00167618(self, &local, t);
        Matrix result;
        func_00441F40(&result);
        func_00441F70(&result, &world, &local);
        v4sf x = F(result.r[0].q), y = F(result.r[1].q), z = F(result.r[2].q), w = F(result.r[3].q);
        world.r[0].q = Q(x); world.r[1].q = Q(y); world.r[2].q = Q(z); world.r[3].q = Q(w);
        self->points[index].q = Q(point(world,F(packPoint(0,-radius,0,1))));
        self->points[index + 1].q = Q(point(world,F(packPoint(0,radius,0,1))));
    } else {
        self->points[index].q = world.r[3].q;
        f32 a = self->angle.curve->Eval(t, self->angle.start, self->angle.delta) * 3.1415927410125732f;
        a += a;
        f32 q = a / 6.2831854820251465f;
        /* matching device: retain the FPU conversion pair used to wrap the angle. */
        __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
        self->points[index+1].q = packPoint(radius * draw->scale,a - q * 6.2831854820251465f,0,0);
    }
    s32 n = self->limit;
    if (self->length < n)
        n = self->length;
    if (n <= 0)
        return;
    Matrix identity;
    func_00441F40(&identity);
    v2di zero = (v2di)(u128)0;
    v2di w = __builtin_mips5900_pcpyud(zero,(v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di y = __builtin_mips5900_pcpyud(w,zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    identity.r[0].q = Q(x);
    identity.r[1].q = (u128)y;
    identity.r[2].q = Q(__builtin_mips5900_prot3w(x));
    identity.r[3].q = (u128)w;
    s32 steps = self->steps;
    f32 scale = -radius * draw->params->factor;
    s32 total = steps * n;
    u128 axis = D_0063D568->axis.q;
    Vec4 colors[4], points[4], lo[4], hi[4];

    Tween *track = &self->color;
    Vec4 start;
    Vec4 *startOut = &start;
    f32 r = self->color.curves[0].Eval(t, GetX(self->color.from), func_0044C39C((v4sf)self->color.delta));
    f32 d0 = func_0044C3A8((v4sf)track->delta);
    f32 g = func_0049DAC0(&track->curves[1], t, GetY(track->from), d0);
    f32 d1 = func_0044C3B8((v4sf)track->delta);
    f32 b = func_0049DAC0(&track->curves[2], t, GetZ(track->from), d1);
    f32 d2 = func_0049E974(track->delta);
    f32 a = func_0049DAC0(&track->curves[3], t, GetW(track->from), d2);
    startOut->q = func_0044BD3C(r, g, b, a);
    v4si from2 = self->color2.from;
    /* matching device: the lane is read after both copies of the first color are stored. */
    asm("" : "+r"(from2));
    f32 x2 = GetX(from2);
    u128 color = start.q;
    v4sf first = F(start.q);
    Tween *track2 = &self->color2;
    Vec4 end;
    Vec4 *endOut = &end;
    f32 r2 = self->color2.curves[0].Eval(t, x2, func_0044C39C((v4sf)self->color2.delta));
    f32 d3 = func_0044C3A8((v4sf)track2->delta);
    f32 g2 = func_0049DAC0(&track2->curves[1], t, func_0044C3A8((v4sf)track2->from), d3);
    f32 d4 = func_0044C3B8((v4sf)track2->delta);
    f32 b2 = func_0049DAC0(&track2->curves[2], t, func_0044C3B8((v4sf)track2->from), d4);
    f32 d5 = func_0049E974(track2->delta);
    f32 a2 = func_0049DAC0(&track2->curves[3], t, func_0049E974(track2->from), d5);
    endOut->q = func_0044BD3C(r2, g2, b2, a2);

    v4sf increment = mul(sub(end.v(), first), 1.0f / (f32)total);
    s32 prevIndex = index - 2;
    if (prevIndex < 0)
        prevIndex = n * 2;
    v4sf p = F(self->points[index].q);
    u128 prev = Q(add(p, sub(p, F(self->points[prevIndex].q))));
    /* matching device: load the full window size first and keep two as
     * the default when only one segment is available. */
    register s32 full asm("t5") = 3;
    s32 count = 2;
    if (n >= 2)
        count = full;
    for (s32 j = 1; j <= count; ++j) {
        EDGE(lo[j], hi[j])
        index -= 2;
        if (index < 0)
            index = n * 2;
    }
    if (n < 2) {
        lo[3] = lo[2];
        hi[3] = hi[2];
    }
    points[2] = lo[0] = lo[1];
    points[3] = hi[0] = hi[1];
    /* matching device: use the vector alias set for the first two colors. */
    *(v4sf *)&colors[3] = *(v4sf *)&colors[2] = first;

    Matrix *weights = &spline;
    for (s32 i = 0; i < n; ++i) {
        if (i >= n - 1)
            weights = &last;
        for (s32 j = 0; j < steps; ++j) {
            v4sf left, right;
            if (steps < 2) {
                left = lo[2].v();
                right = hi[2].v();
            } else {
                f32 f = (f32)(j + 1) / steps;
                v4sf v = point(*weights, F(packPoint(f * f * f, f * f, f, 1)));
                Matrix lm, rm;
                func_0044D264(&lm, lo[0].q, lo[1].q, lo[2].q, lo[3].q);
                left = point(lm, v);
                func_0044D264(&rm, hi[0].q, hi[1].q, hi[2].q, hi[3].q);
                right = point(rm, v);
            }
            points[0] = points[2];
            points[1] = points[3];
            points[2].q = Q(left);
            points[3].q = Q(right);
            colors[0] = colors[2];
            colors[1] = colors[3];
            color = Q(add(F(color), increment));
            colors[3].q = colors[2].q = color;
            f32 uv[4];
            f32 width = self->u1 - self->u0;
            uv[0] = self->u0 + width * ((i * steps + j) / (f32)total);
            uv[1] = self->v0;
            uv[2] = self->u0 + width * ((i * steps + j + 1) / (f32)total);
            uv[3] = self->v1;

            s32 texture = draw->model->texture;
            /* matching device: keep the texture in t6 while loading the flag. */
            asm("" : "+r"(texture));
            s32 flag = draw->model->flag;
            Quad quad(points, texture, uv, 4, colors, flag, scale);
            Renderer *r = D_0063D568;
            Renderer::Submit *table = r->vtable;
            /* matching device: wait for the flag before indexing the table. */
            asm("" : "+r"(table) : "r"(flag));
            /* matching device: hold the table in t4 through the quad stores. */
            register Renderer::Submit *methods asm("t4") = table;
            Renderer::Submit submit = methods[8];
            /* matching device: copy the renderer argument in the call delay slot. */
            asm("" : "+r"(r) : "r"(submit));
            submit(r, &quad, &identity);
            ++r->count;
        }
        lo[0] = lo[1];
        lo[1] = lo[2];
        lo[2] = lo[3];
        hi[0] = hi[1];
        hi[1] = hi[2];
        hi[2] = hi[3];
        EDGE(lo[3], hi[3])
        index -= 2;
        if (index < 0)
            index = n * 2;
    }
}

#undef EDGE

} // namespace TrailDraw
