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

struct Name {
    u128 a, b;
};
struct Obj {
    void *f0;
    s32 f4;
    u8 f8;
    u8 pad9[0xB];
    u8 f14;
};

extern "C" {
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Matrix Puppet_markMatrix(void *, s32);
extern Name D_006D24F0;
void enemyEffect_playWithMatrix(void *, Name *, Matrix *, s32);
void enemy_Flame_setActive(Obj *self, u8 enabled);
}

static inline Matrix RotZ(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f), r1 = simd_Vector_make(-s, c, 0.0f, 0.0f),
         r2 = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

/* Sets whether the flame can hit objects and starts its effect at the rotated mark when enabled. */
void enemy_Flame_setActive(Obj *self, u8 enabled)
{
    self->f8 = enabled;
    if (enabled) {
        Matrix result = Puppet_markMatrix(self->f0, self->f4) * RotZ(1.570796371f);
        Name name = D_006D24F0;
        enemyEffect_playWithMatrix(&self->f14, &name, &result, 1);
    }
}
