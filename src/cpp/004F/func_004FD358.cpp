#include "common.h"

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

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Model {
    u8 pad0[0xD4];
    Matrix *fD4;
};

struct Self {
    u8 pad0[4];
    Model *model;
    u8 pad8[0x28];
    s32 f30;
    s32 f34;
    f32 f38;
    bool f3C;
    f32 f40;
    f32 f44;
    f32 f48;
};

extern "C" {
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_0023CE90(Model *);
void func_004FD358(Self *self);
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

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

void func_004FD358(Self *self)
{
    Matrix *mats = func_0023CE90(self->model);
    Matrix a = *(Matrix *)((self->f34 << 6) + (s32)mats);
    Matrix b = *(Matrix *)((self->f30 << 6) + (s32)self->model->fD4);
    f32 *ph = &self->f38;
    f32 d = self->f40;
    f32 v = *ph;
    *ph = self->f3C ? v + d : v - d;
    f32 base = self->f48;
    f32 s = func_0036DA14(self->f38) * self->f44;
    f32 ang;
    if (self->f3C)
        ang = s + base;
    else
        ang = s - base;
    *(Matrix *)((self->f30 << 6) + (s32)mats) = a * b * RotY(ang);
}
