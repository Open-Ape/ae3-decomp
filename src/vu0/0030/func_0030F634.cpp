/* matching device: -mvu0-use-vf1-vf31 for the vector math. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 is the constant (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vsub(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

struct Matrix {
    u128 x, y, z, w;
    Matrix() throw();
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Name {
    u128 lo, hi;
};

struct Model {
    u8 pad[0x40];
    Vec4 center;
};

extern "C" {
extern const Name D_007062E0;
void func_00441F70(Matrix *, const Matrix *, const Matrix *) throw();
u128 func_0044BD3C(f32, f32, f32, f32) throw();
f32 func_00271E84(u128) throw();
Matrix func_00277E6C(Model *, const Name &) throw();
}

/* A uniform scale matrix. */
static inline Matrix Scale(f32 k)
{
    Matrix m;
    v4sf s = (v4sf)func_0044BD3C(k, k, k, 0.0f);
    m.x = (u128)__builtin_mips5900_vsub(14, s, s, s);
    m.y = (u128)__builtin_mips5900_vsub(13, s, s, s);
    m.z = (u128)__builtin_mips5900_vsub(11, s, s, s);
    m.w = (u128)unit;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

/* The matrix of a named part of the model, scaled about the model's center. */
extern "C" Matrix func_0030F634(Model *model)
{
    Name name = D_007062E0;
    Matrix out = func_00277E6C(model, name);
    out.w = (Vec4(out.w) - model->center).q;
    f32 k = func_00271E84(model->center.q);
    out = Scale(k) * out;
    out.w = (Vec4(out.w) + model->center).q;
    return out;
}
