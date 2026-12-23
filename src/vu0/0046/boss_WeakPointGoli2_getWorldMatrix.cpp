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

struct Part {
    u8 pad[0xE0];
    void *p;
};
struct boss_WeakPointGoli2 {
    u8 pad0[0xF0];
    u128 fF0;
    u8 pad100[0x24];
    s32 f124;
    u8 pad128[0x4];
    Part *f12C;
    u8 pad130[0x8];
    f32 f138;
    f32 f13C;
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void *func_0010F894(void *);
Matrix func_00105710(void *, s32);
Matrix *func_004585E0(Matrix *, u128);
Matrix boss_WeakPointGoli2_getWorldMatrix(boss_WeakPointGoli2 *self);
}

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = func_0044BD3C(0.0f, c, s, 0.0f),
         r2 = func_0044BD3C(0.0f, -s, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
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

static inline Matrix Scale(f32 s)
{
    Matrix m;
    return Matrix(*func_004585E0(&m, func_0044BD3C(s, s, s, 0)));
}
Matrix boss_WeakPointGoli2_getWorldMatrix(boss_WeakPointGoli2 *self)
{
    Matrix result =
        func_00105710(func_0010F894(self->f12C->p), self->f124) * RotX(self->f138) * Scale(self->f13C);
    self->fF0 = result.r[3].q;
    return result;
}
