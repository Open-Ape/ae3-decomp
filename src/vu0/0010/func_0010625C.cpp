#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack lane pairs with ppacw; the low pair stays in t5, where both vectors share it. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    register v4si xy asm("t5");
    v4si zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* matching device: as MakeVec4, with the high pair in t7. */
static inline v4si MakeRow4(f32 x, f32 y, f32 z, f32 w)
{
    register v4si xy asm("t5");
    register v4si zw asm("t7");
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* matching device: bind the VU constant vector. */
register v4sf vz asm("vf0");

struct Matrix {
    v4sf r[4];
    Matrix(const Matrix &m)
    {
        /* matching device: the last row passes through t4. */
        register v4si last asm("t4");
        r[0] = m.r[0];
        v4sf y = m.r[1];
        r[2] = m.r[2];
        r[1] = y;
        last = (v4si)m.r[3];
        r[3] = (v4sf)last;
    }
};

static inline v4sf Transform(const Matrix &m, v4sf p)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, m.r[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], p, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, m.r[3], p, 8, o);
    return o;
}

static inline v4sf Normalized(v4sf v)
{
    v4sf d;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* Unit forward direction (+Z) of a matrix, without its translation. */
extern "C" v4sf func_0010625C(const Matrix *in)
{
    Matrix m(*in);
    m.r[3] = (v4sf)MakeRow4(0.0f, 0.0f, 0.0f, 1.0f);
    v4sf forward = (v4sf)MakeVec4(0.0f, 0.0f, 1.0f, 0.0f);
    return Normalized(Transform(m, forward));
}
