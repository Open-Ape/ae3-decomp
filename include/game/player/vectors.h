#ifndef GAME_PLAYER_VECTORS_H
#define GAME_PLAYER_VECTORS_H

/*
 * Vectors in one 128-bit register: x, y, z and w from the lowest word up. The game keeps positions, directions and colors as
 * 128-bit integers and uses the vector unit only for the arithmetic, so the functions here take whichever of the two a source
 * has at hand. They need the option -mvu0-use-vf1-vf31.
 *
 * The y axis points up. Positions and lengths are in units of the stages: the player is about 15 units high.
 */

#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int VecWords __attribute__((vector_size(16)));
typedef short VecHalves __attribute__((mode(V8HI)));
typedef long VecPairs __attribute__((mode(V2DI)));

/* A vector as a union, which was probably the original type. A load through it keeps its place among the stores of floats. */
union VecUnion {
    u128 v;
    f32 lanes[4];
};

/* matching device: the constant register of the vector unit, (0, 0, 0, 1) */
register Vec vecUnit asm("vf0");

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec subtract(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 factor) { return __builtin_mips5900_vmulf(15, v, factor, v); }

/* The lanes of a vector as floats. */
static inline f32 getX(u128 v)
{
    f32 x;
    /* matching device: the low word goes to the floating-point unit without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getX(Vec v) { return getX((u128)v); }
static inline f32 getY(u128 v) { return getX((u128)__builtin_mips5900_prot3w((VecWords)v)); }
static inline f32 getY(Vec v) { return getY((u128)v); }
static inline f32 getZ(u128 v) { return getX((u128)__builtin_mips5900_pcpyud((VecPairs)v, (VecPairs)(s128)0)); }
static inline f32 getZ(Vec v) { return getZ((u128)v); }

/* The vector with another y or w. */
static inline u128 withY(u128 v, f32 y)
{
    VecWords low;
    /* matching device: the new y goes between x and the upper half, which keeps z and w. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    VecPairs high = __builtin_mips5900_pcpyud((VecPairs)v, (VecPairs)v);
    return (u128)__builtin_mips5900_pcpyld(high, (VecPairs)low);
}
static inline Vec withY(Vec v, f32 y) { return (Vec)withY((u128)v, y); }
static inline u128 withW(u128 v, f32 w)
{
    VecWords high;
    /* matching device: the new w is packed beside z. */
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(w), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((VecPairs)__builtin_mips5900_prot3w(high), (VecPairs)v);
}

/* Four floats as a vector. The game has two versions, which pack the pairs in another order. */
static inline u128 packPair(f32 low, f32 high)
{
    u128 pair;
    /* matching device: packs the words of two floats without memory in between. */
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}
static inline u128 makeVec(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = packPair(x, y);
    u128 zw = packPair(z, w);
    return (u128)__builtin_mips5900_ppacw((VecWords)zw, (VecWords)xy);
}
static inline u128 makeVecHighFirst(f32 x, f32 y, f32 z, f32 w)
{
    u128 zw = packPair(z, w);
    u128 xy = packPair(x, y);
    return (u128)__builtin_mips5900_ppacw((VecWords)zw, (VecWords)xy);
}

/* x*x + y*y + z*z in the x lane, and the usual functions that need it. */
static inline Vec dotVec(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}
static inline f32 dot(Vec a, Vec b) { return getX(dotVec(a, b)); }
static inline f32 length(Vec v) { return __builtin_sqrtf(dot(v, v)); }
static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inverse, d);
    return d;
}

/* (0, 1, 0, 0) and (0, 0, 1, 0) */
static inline Vec upAxis()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, vecUnit, vecUnit, v);
    return __builtin_mips5900_vaddbc(2, vecUnit, vecUnit, 8, v);
}
static inline Vec forwardAxis()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, vecUnit, vecUnit, v);
    return __builtin_mips5900_vaddbc(4, vecUnit, vecUnit, 8, v);
}

/* A name of up to 15 letters that fills one register: states, parts and points of objects. Two of them are compared at once. */
struct ShortName {
    char text[16];
    operator u128() const { return *(const u128 *)text; }
} __attribute__((aligned(16)));

static inline s64 sameName(u128 a, u128 b)
{
    VecWords equal = __builtin_mips5900_pceqw((VecWords)a, (VecWords)b);
    VecHalves packed = __builtin_mips5900_ppach((VecHalves)(u128)0, (VecHalves)equal);
    u128 bits = (u128)packed;
    s64 same = ~(s64)bits;
    /* matching device: makes the answer 0 or 1 and keeps it as a number, apart from the branch that follows. */
    asm("sltiu %0,%0,1" : "+r"(same));
    asm("" : "+r"(same));
    return same;
}

/* The axes and the position of a thing. */
struct AxisMatrix {
    u128 x, y, z, position;
};

/* The matrix that only moves. */
static inline void setTranslation(AxisMatrix &m, Vec to)
{
    Vec position;
    position = __builtin_mips5900_vmove(7, to, position);
    position = __builtin_mips5900_vmove(8, vecUnit, position);
    VecPairs zero = (VecPairs)(u128)0;
    VecPairs w = __builtin_mips5900_pcpyud(zero, (VecPairs)__builtin_mips5900_prot3w((VecWords)vecUnit));
    VecPairs y = __builtin_mips5900_pcpyud(w, zero);
    VecWords x = __builtin_mips5900_prot3w((VecWords)y);
    VecWords z = __builtin_mips5900_prot3w(x);
    m.x = (u128)x;
    m.y = (u128)y;
    m.position = (u128)position;
    m.z = (u128)z;
}

extern "C" {
f32 simd_getY(u128 v);              /* the y of a vector */
u128 Vector_withHeight(u128 v, f32 y);      /* the vector with another y */
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);  /* four floats as a vector */
void Matrix_construct(void *matrix);       /* the empty constructor of a matrix */
}

#endif
