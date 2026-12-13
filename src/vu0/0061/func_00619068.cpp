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

struct Obj {
    u8 pad0[0x90];
    f32 f90;
    u8 pad94[0x4];
    s32 f98;
    s32 f9C;
    s32 fA0;
    s32 fA4;
};

extern "C" {
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void *func_00276148(int);
Matrix *func_0023CDB4(void *);
void func_0023CF80(void *);
void func_00619068(Obj *self);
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

void func_00619068(Obj *self)
{
    void *model = func_00276148(self->f98);
    Matrix *m = func_0023CDB4(model);
    if (self->f9C >= 0)
        m[self->f9C] = m[self->f9C] * RotY(self->f90 * 0.99999994f);
    if (self->fA0 >= 0)
        m[self->fA0] = m[self->fA0] * RotY(self->f90 * 1.3333333f);
    if (self->fA4 >= 0)
        m[self->fA4] = m[self->fA4] * RotY(self->f90);
    func_0023CF80(model);
}
