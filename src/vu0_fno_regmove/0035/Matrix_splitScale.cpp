/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins and -fno-regmove keeps the row copies in order. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix;
extern "C" {
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
}

struct Matrix {
    Vec row[4];
    Matrix() { Matrix_construct(this); }
};

static inline f32 GetX(Vec v)
{
    f32 f;
    /* matching device: read the low word as a float without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 Length(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(GetX(d));
}

static inline Vec MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the lanes in integer registers. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Reciprocal(Vec v)
{
    Vec r;
    r = __builtin_mips5900_vaddf(1, unit, __builtin_mips5900_vwaitq(__builtin_mips5900_vdiv(unit, 8, v, 1)), r);
    /* matching device: finish each lane before the next division overwrites Q. */
    __asm__("" : "+j"(v), "+j"(r));
    r = __builtin_mips5900_vaddf(2, unit, __builtin_mips5900_vwaitq(__builtin_mips5900_vdiv(unit, 8, v, 2)), r);
    /* matching device: the same for the second lane. */
    __asm__("" : "+j"(v), "+j"(r));
    r = __builtin_mips5900_vaddf(4, unit, __builtin_mips5900_vwaitq(__builtin_mips5900_vdiv(unit, 8, v, 4)), r);
    return r;
}

static inline Matrix Scaling(Vec v)
{
    Matrix m;
    Vec a = v, b = v, c = v;
    m.row[0] = __builtin_mips5900_vsub(14, a, a, a);
    m.row[1] = __builtin_mips5900_vsub(13, b, b, b);
    m.row[2] = __builtin_mips5900_vsub(11, c, c, c);
    m.row[3] = unit;
    return m;
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

/* Splits a matrix into its three axis lengths and the matrix without that scale. */
extern "C" void Matrix_splitScale(Matrix *rotation, Vec *scale, const Matrix *m)
{
    *scale = MakeVec4(Length(m->row[0]), Length(m->row[1]), Length(m->row[2]), 0.0f);
    Matrix inverse = Scaling(Reciprocal(*scale));
    *rotation = *m * inverse;
}
