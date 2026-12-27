#ifndef GAME_BOSSES_BOSS_VU_H
#define GAME_BOSSES_BOSS_VU_H

/* Vectors and matrices on the vector unit, as the shared code of the bosses uses them. Needs -mvu0-use-vf1-vf31. */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/boss_matrix.h"

/* The same 128 bits in another type. */
static inline u128 bits(VuWords v) { return (u128)v; }
static inline u128 bits(VuFloats v) { return (u128)v; }
static inline u128 bits(VuDoublewords v) { return (u128)v; }
static inline VuFloats floats(u128 v) { return (VuFloats)v; }

/* matching device: x of a vector; the low word of a quadword moves to a float register. */
static inline f32 lowFloat(VuFloats v)
{
    f32 f;
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* The sum of the products of x, y and z, in lane x. */
static inline VuFloats dot(VuFloats a, VuFloats b)
{
    VuFloats d;
    d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 length(VuFloats v)
{
    return __builtin_sqrtf(lowFloat(dot(v, v)));
}

static inline VuFloats normalized(VuFloats v)
{
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, dot(v, v), 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

static inline VuFloats difference(VuFloats a, VuFloats b)
{
    VuFloats d;
    return __builtin_mips5900_vsub(15, a, b, d);
}

static inline VuWords packVector(f32 x, f32 y, f32 z, f32 w)
{
    VuWords xy, zw;
    /* matching device: pack the bits of two floats as words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* A lane of a vector in memory: what is left of the class for one number of a vector. */
struct LaneOf {
    u128 *vector;
    s32 lane;
};

/* matching device: a translation for functions that take it by address, with three rows as words. */
struct TranslationRows {
    VuWords x, y, z;
    VuFloats w;
    TranslationRows() {}
    TranslationRows(const TranslationRows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* matching device: translationMatrix (boss_matrix.h) without its reserved register, for other result types. */
template <class Rows, class Row>
static inline __attribute__((always_inline)) Rows makeTranslation(u128 position)
{
    Rows m;
    Matrix_construct(&m);
    VuFloats w;
    w = __builtin_mips5900_vmove(7, (VuFloats)position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords last = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(last, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (Row)x;
    m.y = (Row)y;
    m.z = (Row)z;
    return Rows(m);
}

static inline TranslationRows translationRows(u128 position) { return makeTranslation<TranslationRows, VuWords>(position); }
static inline TranslationMatrix translationOf(u128 position) { return makeTranslation<TranslationMatrix, VuDoublewords>(position); }

/* The matrix that changes nothing. */
struct IdentityMatrix {
    VuWords x, y, z, w;
    IdentityMatrix() { Matrix_construct(this); }
    IdentityMatrix(const IdentityMatrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

static inline IdentityMatrix identityMatrix()
{
    IdentityMatrix m;
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords w = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(w, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = (VuWords)w;
    m.x = x;
    m.y = (VuWords)y;
    m.z = z;
    return IdentityMatrix(m);
}

#endif
