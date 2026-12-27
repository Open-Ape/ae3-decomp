#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline u128 Q(v2di a) { return (u128)a; }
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

extern "C" {
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Matrix *Puppet_getLocalMatrices(void *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = simd_Vector_make(0.0f, c, s, 0.0f),
         r2 = simd_Vector_make(0.0f, -s, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix Identity()
{
    Matrix m;
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.r[3].q = Q(r3);
    m.r[1].q = Q(r1);
    m.r[0].q = Q(r0);
    m.r[2].q = Q(r2);
    return Matrix(m);
}

static inline Matrix ScaleV(u128 v)
{
    Matrix m;
    v4sf s = F(v);
    m.r[0].q = Q(__builtin_mips5900_vsub(14, s, s, s));
    m.r[1].q = Q(__builtin_mips5900_vsub(13, s, s, s));
    m.r[2].q = Q(__builtin_mips5900_vsub(11, s, s, s));
    m.r[3].q = Q(vz);
    return Matrix(m);
}

static inline Matrix Scale(f32 k)
{
    Matrix m;
    v4sf s = F(simd_Vector_make(k, k, k, 0.0f));
    m.r[0].q = Q(__builtin_mips5900_vsub(14, s, s, s));
    m.r[1].q = Q(__builtin_mips5900_vsub(13, s, s, s));
    m.r[2].q = Q(__builtin_mips5900_vsub(11, s, s, s));
    m.r[3].q = Q(vz);
    return Matrix(m);
}

struct Joint {
    void *model;
    s32 index;
    bool visible;
    bool reset;
    u8 padA[2];
    f32 scale;
    u8 pad10[4];
    f32 angle;
};

/* Before drawing, scales a hidden drill to zero or applies its scale after resetting the axes or rotating about X. */
extern "C" void enemy_Drill_preDraw(Joint *self)
{
    if (self->model == 0)
        return;
    Matrix *mats = Puppet_getLocalMatrices(self->model);
    if (self->visible) {
        if (self->reset) {
            Matrix *dst = mats + self->index;
            u128 t = dst->r[3].q;
            *dst = Identity();
            ((Matrix *)((s32)mats + (self->index << 6)))->r[3].q = t;
        } else {
            Matrix *dst = (Matrix *)((self->index << 6) + (s32)mats);
            *dst = *dst * RotX(self->angle);
        }
        Matrix *dst = (Matrix *)((self->index << 6) + (s32)mats);
        *dst = *dst * ScaleV(MakeVec4(self->scale, self->scale, self->scale, 0.0f));
    } else {
        Matrix *dst = (Matrix *)((self->index << 6) + (s32)mats);
        *dst = *dst * Scale(0.0f);
    }
}
