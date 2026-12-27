/* matching device: enable VU0 for the basis calculations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec x, y, z, origin; } Basis;
typedef struct { s128 x, y, z, origin; } Matrix;

/* matching device: vf0 supplies zero and one. */
register Vec unit asm("vf0");

void Matrix_construct(void *);
Vec *Matrix_multiply(Matrix *, const Matrix *, const Basis *);

static inline Vec Midpoint(Vec a, Vec b)
{
    Vec sum = __builtin_mips5900_vadd(15, a, b, a);
    return __builtin_mips5900_vmulf(15, sum, 0.5f, sum);
}

static inline Vec Cross(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return __builtin_mips5900_vmulbc(8, unit, unit, 1, v);
}

static inline Vec Normalize(Vec v)
{
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    Vec n = __builtin_mips5900_vmulf(15, v, inv, sq);
    /* matching device: preserve the input through normalization. */
    asm("" : "+j"(n) : "j"(v));
    return n;
}

/* The four positions at offsets 0x40 through 0x70 define the local axes. */
void MGSMetalBody_tiltMatrix(Matrix *out, const Vec *points)
{
    Basis m;
    Matrix product;
    Matrix_construct(&m);
    /* matching device: keep the first point in vf2 for the edge midpoint. */
    register Vec a asm("vf2") = points[4];
    Vec b = points[5];
    /* matching device: keep the shared midpoint in vf3. */
    register Vec middle asm("vf3") = Midpoint(Midpoint(a, points[7]), Midpoint(b, points[6]));
    Vec db = __builtin_mips5900_vsub(15, b, middle, b);
    /* matching device: reuse vf1 for the offset and the first cross product. */
    register Vec da asm("vf1") = __builtin_mips5900_vsub(15, a, middle, a);
    asm("" : "+j"(da));
    m.origin = middle;
    Vec y = Normalize(Cross(db, da));
    Vec edge = Midpoint(a, b);
    Vec forward = __builtin_mips5900_vsub(15, edge, middle, edge);
    /* matching device: finish the edge midpoint before storing the Y axis. */
    asm("" : "+j"(y) : "j"(edge));
    m.y = y;
    Vec x = Normalize(Cross(y, forward));
    /* matching device: this boundary keeps X in vf1 and avoids a vmove after the store. */
    while (0) {}
    /* matching device: put the product pointer in a0 ahead of the X store. */
    register Matrix *next asm("a0") = &product;
    /* matching device: order the X store after the argument move. */
    asm("sqc2 %1,%0" : "=m"(m.x) : "j"(x), "r"(next));
    /* matching device: keep X in the vector unit for the last cross product. */
    asm("" : "+j"(x));
    Vec last = Cross(x, y);
    /* matching device: keep Y live until the new Z axis is complete. */
    asm("" : "+j"(last) : "j"(y));
    m.z = last;
    Matrix_construct(next);
    Matrix_multiply(&product, out, &m);
    *out = product;
}
