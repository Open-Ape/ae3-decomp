/* Builds a placement matrix: move to a position, turn towards a front vector, tilt to an up vector, scale, then move
   by an offset. Parameter names are inferred from the callers. */
/* matching device: -mvu0-use-vf1-vf31 for the axis products and the matrix rows. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef m2c_ee_v2di Pair;
typedef m2c_ee_v4si Words;

/* matching device: vf0 supplies zero in XYZ and one in W. */
register Vec unit asm("vf0");

struct Matrix;
extern "C" {
void Matrix_setRows(Matrix *, s128, s128, s128, s128) throw();
void Matrix_construct(void *) throw();
Matrix *Matrix_multiply(Matrix *, const void *, const void *) throw();
}

struct Matrix {
    s128 row[4];
    Matrix() { Matrix_construct(this); }
    Matrix(s128 x, s128 y, s128 z, s128 w) { Matrix_setRows(this, x, y, z, w); }
};

/* matching device: the basis is copied as doubleword pairs and the translation as floats. */
struct Rows {
    Pair x;
    Pair y;
    Pair z;
    Vec w;
    Rows() { Matrix_construct(this); }
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct ScaleRows {
    s128 r[4];
    ScaleRows() { Matrix_construct(this); }
    ScaleRows(const ScaleRows &m)
    {
        r[0] = m.r[0];
        r[1] = m.r[1];
        r[2] = m.r[2];
        r[3] = m.r[3];
    }
};

template <class A, class B>
static inline Matrix operator*(const A &a, const B &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Rows Translate(s128 t)
{
    Rows m;
    // The two masked moves write all four lanes.
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair z = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(z, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, z);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = (Pair)r0;
    m.y = (Pair)r1;
    m.z = (Pair)r2;
    return Rows(m);
}

static inline ScaleRows Scale(s128 scale)
{
    ScaleRows m;
    Vec s = (Vec)scale;
    m.r[0] = (s128)__builtin_mips5900_vsub(14, s, s, s);
    m.r[1] = (s128)__builtin_mips5900_vsub(13, s, s, s);
    m.r[2] = (s128)__builtin_mips5900_vsub(11, s, s, s);
    m.r[3] = (s128)unit;
    return ScaleRows(m);
}

/* matching device: interleave the low words of a scalar and a vector. */
#define PEXTLW(a, b) __extension__ ({ s128 _r; __asm__("pextlw %0,%1,%2" : "=r"(_r) : "r"(a), "r"(b)); _r; })

static inline s128 SetY(s128 v, f32 y)
{
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), PEXTLW(y, v));
}

static inline s128 SetZ(s128 v, f32 z)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(PEXTLW(z, m2c_ee_pcpyud(v, v))), v);
}

static inline s128 SetW(s128 v, f32 w)
{
    s128 zw = m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v));
    return m2c_ee_pcpyld(zw, v);
}

static inline s128 Cross(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)a, (Vec)b), (Vec)b, (Vec)a);
}

static inline s128 Normalize(s128 q)
{
    Vec v = (Vec)q;
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return (s128)v;
}

extern "C" Matrix makePlacement(const s128 *position, const s128 *front, const s128 *up, const s128 *scale,
                                const s128 *offset)
{
    s128 y = SetY(0, 1.0f);
    s128 f = *front;
    Matrix turn(SetW(Cross(y, f), 0.0f), y, SetW(f, 0.0f), (s128)unit);
    s128 z = SetZ(0, 1.0f);
    s128 u = *up;
    s128 x = SetW(Normalize(Cross(u, z)), 0.0f);
    Matrix tilt(x, SetW(u, 0.0f), SetW(Cross(x, u), 0.0f), (s128)unit);
    return Translate(*position) * turn * tilt * Scale(*scale) * Translate(*offset);
}
