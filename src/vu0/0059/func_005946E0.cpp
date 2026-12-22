#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline v4sf Scale(v4sf v, f32 t)
{
    return __builtin_mips5900_vmulf(15, v, t, v);
}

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

typedef long long v2di __attribute__((vector_size(16)));

static inline u128 SetY(u128 v, f32 y)
{
    v4si t;
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "r"(v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}

register v4sf vz asm("vf0");

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Actor {
    u8 pad0[0x10];
    u8 f10[0xD0];
    v4sf fE0;
    u8 padF0[0x110];
    f32 f200;
    f32 f204;
    u8 pad208[8];
    u128 f210;
    u128 f220;
    u128 f230;
    f32 f240;
    f32 f244;
    u8 pad248[4];
    f32 f24C;
    f32 f250;
    f32 f254;
    u8 pad258[0x178];
    u8 f3D0[0x47C];
    s32 f84C;
};

struct Self {
    u8 pad0[0x20];
    Actor *actor;
#ifdef VERSION_SCPS_15096
    u8 pad24[0x2C];
#else
    u8 pad24[0x3C];
#endif
    f32 f60;
#ifdef VERSION_SCPS_15096
    u8 pad64[0x1C];
#else
    u8 pad64[0x18];
#endif
    s32 f7C;
};

extern char D_0070D380[];

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_0044C3A8(u128);
u128 func_0047DACC(u128, f32);
void func_003555C4(void *);
void func_00349B50(void *, const char *);
void func_00343FB8(Actor *);
s32 func_00344E14(Actor *);
s32 func_0033E930(Actor *, s32, f32, f32);
s32 func_005946E0(Self *self);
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

s32 func_005946E0(Self *self)
{
    Actor *a = self->actor;
    if (self->f7C == 0) {
        func_003555C4(a->f10);
        Matrix m = RotY(self->f60 * 0.785398066f);
        u128 p = SetY(Q(Apply(m, Scale(a->fE0, 90.0f))), 180.0f);
        u128 r = func_0047DACC(p, 0.0f);
        a->f210 = r;
        a->f230 = r;
        a->f220 = r;
        a->f204 = 0.0f;
        a->f200 = 0.0f;
        f32 h = func_0044C3A8(p);
        a->f84C = 2;
        a->f24C = h;
        a->f254 = h;
        a->f244 = 0.0f;
        a->f240 = 0.0f;
        a->f250 = h;
        func_00349B50(a->f3D0, D_0070D380);
        self->f7C++;
    }
    if (self->f7C == 1)
        func_00343FB8(a);
    if (func_00344E14(a))
        return func_0033E930(a, 1, 1.0f, -300.0f);
    return 0;
}
