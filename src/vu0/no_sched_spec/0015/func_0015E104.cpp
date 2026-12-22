/* matching device: -fno-sched-spec keeps the first cross product below the branch. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 holds the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Vec4 {
    u128 q;
    Vec4() {}
};

/* One float lane of a vector. */
struct Lane {
    Vec4 *vector;
    s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
};

struct Matrix {
    Vec4 row[4];
};

static inline s32 equal(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(u128)0, (Halves)mask);
    u128 full = (u128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* v with its W lane replaced. */
static inline u128 withW(u128 v, f32 w)
{
    Words zw;
    /* matching device: pack the new W word behind the old X and Z. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (u128)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

/* matching device: withW with an unused input, which keeps that value in its own register until here. */
static inline u128 withWKeep(u128 v, f32 w, Pair keep)
{
    Words zw;
    asm("ppacw %0,%1,%2" : "=&r"(zw) : "r"(w), "r"(v), "r"(keep));
    zw = __builtin_mips5900_prot3w(zw);
    return (u128)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

static inline Words rotate(Words v) { return __builtin_mips5900_prot3w(v); }

/* Builds a matrix whose Y axis is the direction and whose fourth row is the origin. */
extern "C" void func_0015E104(Matrix *m, Vec4 direction, u128 origin)
{
    Pair mask, word, rest;
    Words zw, up;
    u128 old;
    f32 value, one;
    /* matching device: these three values take the registers of the original. */
    register f32 zero asm("$13");
    register s32 shift asm("$12");
    register Words xy asm("$13");

    /* direction.w = 0, by rotating the value and its mask into the lane. */
    mask = (Pair)(u128)0xFFFFFFFF;
    Lane lane(&direction, 3);
    shift = 16 - lane.index * 4;
    value = 0.0f;
    one = 1.0f;
    zero = 0.0f;
    /* matching device: the float is masked as a raw register, without a move to an integer variable. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    old = lane.vector->q;
    /* matching device: one shift amount rotates the value and its mask into the lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1" : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    rest = __builtin_mips5900_pand((Pair)old, mask);
    /* matching device: keeps the store of the direction below the comparison. */
    asm("" : "=m"(direction));
    rest = __builtin_mips5900_por(rest, word);
    /* matching device: keeps the joined direction between the two packed halves of the up vector. */
    asm("" : "+r"(rest));

    /* up = (0, 1, 0, 0) */
    /* matching device: pack the scalar pairs before joining them into one quadword. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(value), "r"(value));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(one), "r"(zero));
    up = __builtin_mips5900_ppacw(zw, xy);
    lane.vector->q = (u128)rest;

    Vec a = (Vec)rest, u = (Vec)(u128)up;
    if (equal((u128)rest, (u128)up)) {
        /* The direction is already up: use the plain axes, made from the constant vector. */
        /* matching device: the half-built axis keeps the register of the original. */
        register Pair half asm("$14") = __builtin_mips5900_pcpyud((Pair)(u128)0, (Pair)rotate((Words)unit));
        Words y = (Words)__builtin_mips5900_pcpyud(half, (Pair)(u128)0);
        Words x = rotate(y);
        Words z = rotate(x);
        m->row[0].q = (u128)x;
        m->row[1].q = (u128)y;
        m->row[2].q = (u128)z;
        /* matching device: keeps the last two row stores in order. */
        asm("" : "=m"(m->row[3]) : "m"(m->row[2]));
        m->row[3].q = withWKeep(origin, 1.0f, half);
    } else {
        Vec x = normalize(cross(u, a));
        m->row[0].q = (u128)x;
        m->row[1].q = (u128)rest;
        Vec z = normalize(cross(a, x));
        m->row[2].q = (u128)z;
        m->row[3].q = withW(origin, 1.0f);
    }
}
