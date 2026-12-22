#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: name the VU constant register for the reciprocal square root. */
register Vec unit asm("vf0");

struct Matrix {
    u128 row[4];
};

extern "C" {
void func_0044D264(Matrix *, u128, u128, u128, u128);
void func_00261EF8(Vec, Vec, Matrix *, f32);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Words pair(f32 x, f32 y)
{
    Words v;
    /* matching device: pack two scalars into the even words. */
    asm("ppacw %0,%1,%2" : "=r"(v) : "r"(y), "r"(x));
    return v;
}

static inline u128 makeVec(f32 x, f32 y, f32 z, f32 w)
{
    Words low = pair(x, y);
    Words high = pair(z, w);
    return (u128)__builtin_mips5900_ppacw(high, low);
}

static inline u128 withW(Vec v, f32 w)
{
    Words t;
    /* matching device: pack the new word above the X and Z words. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (u128)__builtin_mips5900_pcpyld((Pair)t, (Pair)v);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec subtract(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* Does its own subtraction in place. The compiler merges it with the caller's late, which decides the registers. */
static inline f32 distance(Vec a, Vec b)
{
    Vec d = subtract(a, b);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(getX(d));
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inverse, d);
    return d;
}

/* Builds a matrix that spans two points. The first row runs along the line, 1.2 times its length or `width`
   (whichever is longer); the third row is a side vector of length `width`; the last row is the midpoint. */
void func_00261EF8(Vec from, Vec to, Matrix *out, f32 width)
{
    u128 middle = withW(scale(add(from, to), 0.5f), 1.0f);
    f32 length = distance(from, to) >? width;
    Vec along = scale(normalized(subtract(from, to)), length);
    u128 up = makeVec(0.0f, 1.4f, 0.0f, 0.0f);
    u128 axis = withW(scale(along, 1.2f), 0.0f);
    u128 side = withW(scale(normalized(cross((Vec)axis, (Vec)up)), width), 0.0f);
    Matrix matrix;
    func_0044D264(&matrix, axis, up, side, middle);
    *out = matrix;
}
