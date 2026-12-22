#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4si a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack the scalar lanes without a memory round trip. */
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
    s32 f38;
    bool f3C;
};

/* The seven steps of the swing. Each holds the factor used when the flag is set, the turn and the tilt. */
struct Table {
    f32 step[7][3];
};

extern "C" {
extern const Table D_006EA470;
extern s32 D_00698E48;
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_0036F548(void *, f32, f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_0023CE90(Model *);
void func_004FCEE8(Self *self);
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

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = func_0044BD3C(0.0f, c, s, 0.0f),
         r2 = func_0044BD3C(0.0f, -s, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotZ(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f), r1 = func_0044BD3C(-s, c, 0.0f, 0.0f),
         r2 = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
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

/* Swings the part by the current step, with a random tilt and roll, and advances to the next step. */
void func_004FCEE8(Self *self)
{
    Matrix *mats = func_0023CE90(self->model);
    Matrix a = *(Matrix *)((self->f34 << 6) + (s32)mats);
    Matrix b = *(Matrix *)((self->f30 << 6) + (s32)self->model->fD4);
    Table table = D_006EA470;
    s32 i = self->f38 / 2;
    f32 turn = table.step[i][1];
    if (self->f3C)
        turn *= table.step[i][0];
    f32 tilt = table.step[i][2] * func_0036F548(&D_00698E48, -2.0f, 1.5f) + 0.25f;
    f32 roll = func_0036F548(&D_00698E48, -0.2f, 0.2f);
    *(Matrix *)((self->f30 << 6) + (s32)mats) = a * b * RotY(turn) * RotX(tilt) * RotZ(roll);
    self->f38 = (self->f38 + 1) % 14;
}
