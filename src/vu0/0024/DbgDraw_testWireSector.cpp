// Builds a scaled matrix turned about X and Y by a growing angle and hands it to the draw routine.
// Names here are inferred from use.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
register v4sf unit asm("vf0");

static inline u128 Pack(f32 x, f32 y)
{
    u128 r;
    /* matching device: pack two scalar words; a quadword result keeps the schedule. */
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 zw = Pack(z, w);
    u128 xy = Pack(x, y);
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Matrix;

extern "C" {
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void boss_Matrix_construct(Matrix *, u128, u128, u128, u128);
u128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
extern f32 D_0073F230;
extern s32 D_0073F234, D_0073F238;
extern s8 D_0072C6C8;
extern u8 D_0072C6E0[];
void DbgDraw_construct(void *);
/* matching device: declared with all four arguments passed here; the definition elsewhere names only the first. */
void DbgDraw_addWireSector(void *, const Matrix *, u128, f32);
}

struct Matrix {
    u128 x, y, z, w;
    Matrix() { Matrix_construct(this); }
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Matrix(u128 a, u128 b, u128 c, u128 d) { boss_Matrix_construct(this, a, b, c, d); }
    void Identity()
    {
        v2di zero = (v2di)(u128)0;
        v2di r = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
        w = (u128)r;
        v2di q = __builtin_mips5900_pcpyud(r, zero);
        y = (u128)q;
        v4si p = __builtin_mips5900_prot3w((v4si)q);
        x = (u128)p;
        z = (u128)__builtin_mips5900_prot3w(p);
    }
    void Set(u128 a, u128 b, u128 c, u128 d) { x = a; y = b; z = c; w = d; }
    void RotX(f32 angle)
    {
        f32 s = fastSin(angle);
        f32 c = fastCos(angle);
        u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = simd_Vector_make(0.0f, c, s, 0.0f),
             r2 = simd_Vector_make(0.0f, -s, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
        Set(r0, r1, r2, r3);
    }
    void RotY(f32 angle)
    {
        f32 s = fastSin(angle);
        f32 c = fastCos(angle);
        u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
             r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
        Set(r0, r1, r2, r3);
    }
};

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

extern "C" void DbgDraw_testWireSector(void)
{
    Matrix base;
    base.Identity();
    Matrix rotX, rotY, world;
    /* matching device: the third row is built first, which fixes the packing order. */
    u128 row2 = MakeVec4(0.0f, 0.0f, 20.0f, 0.0f);
    Matrix scale(MakeVec4(20.0f, 0.0f, 0.0f, 0.0f), MakeVec4(0.0f, 20.0f, 0.0f, 0.0f), row2,
                 MakeVec4(0.0f, 0.0f, 0.0f, 1.0f));
    D_0073F230 += 0.1f;
    rotX.RotX(D_0073F230 * 0.5f);
    rotY.RotY(D_0073F230);
    world = rotX * rotY * scale;
    if (++D_0073F234 >= 200) {
        D_0073F234 = 0;
        if (++D_0073F238 == 20)
            D_0073F238 = 0;
    }
    if (!D_0072C6C8) {
        DbgDraw_construct(D_0072C6E0);
        D_0072C6C8 = 1;
    }
    D_0073F238 = 0x11;
    DbgDraw_addWireSector(D_0072C6E0, &world, MakeVec4(1.0f, 0.0f, 0.0f, 1.0f), 4.5f);
}
