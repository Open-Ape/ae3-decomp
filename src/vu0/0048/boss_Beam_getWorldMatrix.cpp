#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 lets the compiler allocate VU rows. */

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: read the constant lanes in vf0. */
register v4sf vz asm("vf0");

/* matching device: form the vector from two packed pairs. */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack the word lanes on the EE. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the word lanes on the EE. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

struct Matrix {
    u128 r[4];
    Matrix();
};

struct M44;
extern "C" void func_00441F40(void *);
extern "C" void func_00441F70(Matrix *, const Matrix *, const M44 *);

struct M44 {
    v4sf r0, r1, r2, r3;
};

struct ScaleMatrix {
    v4sf r[4];
    /* matching device: defer row initialization to the external constructor. */
    ScaleMatrix() {}

    /* matching device: form the diagonal with masked VU subtracts. */
    ScaleMatrix &scale(v4sf s)
    {
        v4sf z = __builtin_mips5900_vsub(11, s, s, s);
        v4sf x = __builtin_mips5900_vsub(14, s, s, s);
        s = __builtin_mips5900_vsub(13, s, s, s);
        r[1] = s;
        r[0] = x;
        r[2] = z;
        r[3] = vz;
        return *this;
    }
};

/* matching device: keep the scale rows in the caller. */
static inline M44 ScaleV(u128 v)
{
    ScaleMatrix m;
    M44 t;
    func_00441F40((void *)&m);
    t.r3 = vz;
    m.scale((v4sf)v);
    t.r0 = m.r[0];
    t.r1 = m.r[1];
    t.r2 = m.r[2];
    return t;
}

/* matching device: pass both matrices directly to the multiply routine. */
static inline Matrix operator*(const Matrix &a, const M44 &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

/* matching device: construct each local matrix in place. */
inline Matrix::Matrix() { func_00441F40((void *)this); }

/* Position, direction and scale fields are inferred from their uses. */
struct boss_Beam {
    u8 pad[0xF0];
    u128 position, direction;
    u8 gap[0x14];
    f32 height, width;
};

extern "C" Matrix *func_00359EF8(Matrix *, u128, u128, u128);
extern "C" Matrix *func_00359F44(Matrix *, const Matrix *);

/* matching device: return the view by value to keep its local copy. */
static inline Matrix View(u128 eye, u128 dir)
{
    v4sf a = (v4sf)eye, b = (v4sf)dir;
    u128 up = MakeVec4(0.0f, 1.0f, 0.0f, 0.0f);
    u128 target = (u128)__builtin_mips5900_vadd(15, a, b, b);
    Matrix mat;
    return Matrix(*func_00359EF8(&mat, eye, target, up));
}

/* matching device: keep the inverse temporary separate from the view. */
static inline Matrix Inverse(const Matrix &view)
{
    Matrix mat;
    return Matrix(*func_00359F44(&mat, &view));
}

extern "C" Matrix boss_Beam_getWorldMatrix(boss_Beam *p)
{
    Matrix view = View(p->position, p->direction);
    return Inverse(view) * ScaleV(MakeVec4(p->width, p->width, p->height * 0.1f, 0.0f));
}
