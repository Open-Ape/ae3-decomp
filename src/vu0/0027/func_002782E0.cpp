#include "common.h"

// Per-frame update: steps every part, then turns the facing direction towards the target direction by at most the
// turn rate (about the Y axis, on the side given by the cross product), and advances the three animation counters.

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

static inline f32 GetX(v4sf v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 GetY(v4sf v) { return GetX((v4sf)__builtin_mips5900_prot3w((v4si)v)); }

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Counter {
    s32 n;
    u8 pad4[0x10];
};

struct Anim {
    u8 pad0[0x14];
    u8 done;
    u8 pad15[3];
    Counter c[3];
};

struct Self {
    u8 pad0[8];
    u8 active;
    u8 pad9[0xB];
    Anim *anim;
    u8 pad18[0x38];
    u128 dir;
    u128 target;
    u8 pad70[0x58];
    f32 turnTime;
    u8 turning;
    u8 padCD[0xA3];
    s32 parts;
};

extern "C" {
extern f32 D_00635484;
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_002775FC(Self *, s32);
void func_002767F4(Self *);
void func_00274988(u128 *, v4sf *);
void func_002782E0(Self *self);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline v4sf Apply(const Matrix &m, v4sf p)
{
    v4sf t;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), p, 8, t);
}

static inline f32 Dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX(d);
}

static inline v4sf Cross(v4sf a, v4sf b) { return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a); }

static inline void Step(Counter &c, s32 limit)
{
    if (++c.n >= limit)
        c.n = 0;
}

void func_002782E0(Self *self)
{
    if (!self->active)
        return;
    for (s32 i = 0; i < self->parts; i++)
        func_002775FC(self, i);
    func_002767F4(self);
    if (self->turning) {
        f32 a = self->turnTime / D_00635484;
        f32 c = func_0036DBF4(a);
        u128 target = self->target;
        if (c < Dot(F(self->dir), F(target))) {
            self->dir = target;
            self->turning = 0;
        } else {
            f32 angle = 0.0f <= GetY(Cross(F(target), F(self->dir))) ? -a : a;
            Matrix m = RotY(angle);
            v4sf v = Apply(m, F(self->dir));
            func_00274988(&self->dir, &v);
        }
    }
    Anim *an = self->anim;
    if (!an->done) {
        Step(an->c[0], 2);
        Step(an->c[1], 3);
        Step(an->c[2], 4);
        an->done = 1;
    }
}
