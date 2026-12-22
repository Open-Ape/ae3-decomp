/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix {
    u128 x, y, z, pos;
};

extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00359E74(Matrix *, u128);
}

/* matching device: compare with the packed builtin and keep the three mask steps together. */
static inline s32 equal(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 result;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline u128 rotateLanes(u128 a) { return (u128)__builtin_mips5900_prot3w((Words)a); }
static inline u128 upperHalves(u128 a, u128 b) { return (u128)__builtin_mips5900_pcpyud((Pair)a, (Pair)b); }

static inline void setIdentity(Matrix &m)
{
    u128 zero = 0;
    u128 pos = upperHalves(zero, rotateLanes((u128)unit));
    u128 y = upperHalves(pos, zero);
    u128 x = rotateLanes(y);
    u128 z = rotateLanes(x);
    m.pos = pos;
    m.y = y;
    m.x = x;
    m.z = z;
}

static inline Vec scale(Vec v, f32 k)
{
    Vec result = __builtin_mips5900_vmulf(15, v, k, v);
    return result;
}

static inline Vec sum(Vec d)
{
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 dot(Vec a, Vec b)
{
    f32 result;
    /* matching device: extract the low word of the sum. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(sum(__builtin_mips5900_vmul(15, a, b, a))));
    return result;
}

/* The result reuses the squared length. */
static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* Replaces the Y lane while keeping X, Z and W. */
static inline Vec withY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: insert Y in the low pair in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

/* Replaces the W lane while keeping X, Y and Z. */
static inline Vec withW(Vec v, f32 w)
{
    Words zw;
    /* matching device: pack Z with W in a general register before copying X and Y. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (Vec)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

/* The rotation that turns one unit vector into the other. */
static inline Vec between(Vec from, Vec to)
{
    f32 s = dot(from, to) + 1.0f;
    s = __builtin_sqrtf(s + s);
    return withW(scale(cross(from, to), 1.0f / s), s * 0.5f);
}

/* The product of two rotations. */
static inline u128 multiply(u128 a_, u128 b_)
{
    Vec a = (Vec)a_;
    Vec b = (Vec)b_;
    Vec m, r, t;
    r = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    m = __builtin_mips5900_vmul(15, a, b, m);
    r = __builtin_mips5900_vmaddbc(15,
        __builtin_mips5900_vmaddbc(15, __builtin_mips5900_vmulbc(15, b, a, 8, b), a, b, 8, a), r, unit, 8, r);
    t = __builtin_mips5900_vsubbc(15, m, m, 1, t);
    t = __builtin_mips5900_vmsubbc(15, t, unit, m, 2, t);
    r = __builtin_mips5900_vmsubbc(8, t, unit, m, 4, r);
    return (u128)r;
}

/* Turns the rotation so that its Z axis faces the direction, seen from above. */
extern "C" u128 func_00195F40(const u128 *rotation, const u128 *direction)
{
    Matrix m, spare, turned;
    func_00441F40(&m);
    u128 q = *rotation;
    /* A unit rotation skips the conversion. */
    if (equal(q, (u128)unit)) {
        func_00441F40(&turned);
        setIdentity(turned);
        spare = turned;
        m = turned;
    } else {
        func_00441F40(&spare);
        turned = *func_00359E74(&spare, q);
        m = turned;
    }
    Vec to = normalized(withY((Vec)*direction, 0.0f));
    Vec turn = between((Vec)m.z, to);
    return multiply(*rotation, (u128)turn);
}
