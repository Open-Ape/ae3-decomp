#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline u128 Q(v2di a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

/* matching device: ppacw pack helper (retail inline asm, as m2c_ee_ppacw_bits in include/m2c_ee_packed.h) */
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
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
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

struct Model_001AC620 {
    u8 pad[0x50];
    Matrix m;
};
struct Obj_001AC620 {
    u8 pad[0xA4];
    Model_001AC620 *model;
    u8 padA8[4];
    f32 unkAC;
};
extern "C" void SoftTriangle_place(Obj_001AC620 *, Matrix *);

/* Starts a five-second drop simulation using the magazine's current transform at twice its scale. */
extern "C" void enemy_MonkeyRobotMagazine_drop(Obj_001AC620 *self)
{
    Matrix r = self->model->m * Scale(2.0f);
    SoftTriangle_place(self, &r);
    self->unkAC = 5.0f;
}
