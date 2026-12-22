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
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_0044D264(Matrix *, u128, u128, u128, u128);
u128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
extern f32 D_0073F230;
extern s32 D_0073F234, D_0073F238;
extern s8 D_0072C6C8;
extern u8 D_0072C6E0[];
void func_002478EC(void *);
/* matching device: declared with all four arguments passed here; the definition elsewhere names only the first. */
void func_00248070(void *, const Matrix *, u128, f32);
}

struct Matrix {
    u128 x, y, z, w;
    Matrix() { func_00441F40(this); }
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Matrix(u128 a, u128 b, u128 c, u128 d) { func_0044D264(this, a, b, c, d); }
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
        f32 s = func_0036DA14(angle);
        f32 c = func_0036DBF4(angle);
        u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = func_0044BD3C(0.0f, c, s, 0.0f),
             r2 = func_0044BD3C(0.0f, -s, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
        Set(r0, r1, r2, r3);
    }
    void RotY(f32 angle)
    {
        f32 s = func_0036DA14(angle);
        f32 c = func_0036DBF4(angle);
        u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
             r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
        Set(r0, r1, r2, r3);
    }
};

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

extern "C" void func_00248B3C(void)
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
        func_002478EC(D_0072C6E0);
        D_0072C6C8 = 1;
    }
    D_0073F238 = 0x11;
    func_00248070(D_0072C6E0, &world, MakeVec4(1.0f, 0.0f, 0.0f, 1.0f), 4.5f);
}
