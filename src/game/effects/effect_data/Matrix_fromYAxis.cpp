/*
 * A part of effect_data.cpp that needs another option.
 * matching device: -fno-sched-spec keeps the first cross product below the branch.
 */
#include "game/effects/effect_data.h"

typedef VecWords Words;
typedef VecPairs Pair;

static inline s32 equal(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    VecHalves packed = __builtin_mips5900_ppach((VecHalves)(u128)0, (VecHalves)mask);
    u128 full = (u128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

/* matching device: withW with an unused input, which keeps that value in its own register until here. */
static inline u128 withWKeep(u128 v, f32 w, Pair keep)
{
    Words zw;
    asm("ppacw %0,%1,%2" : "=&r"(zw) : "r"(w), "r"(v), "r"(keep));
    zw = __builtin_mips5900_prot3w(zw);
    return (u128)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

static inline Words turned(Words v) { return __builtin_mips5900_prot3w(v); }

/*
 * Builds the axes of a thing that points along a direction, at a position: the direction (of length 1, its w is ignored)
 * becomes the y axis. The x axis is level, the z axis is square to both. If the direction is exactly up, nothing is turned.
 * The effects use it, many bullets and the fire breath.
 */
extern "C" void Matrix_fromYAxis(Matrix *self, simd::Vector direction, u128 position)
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
    Lane w(&direction, 3);
    shift = 16 - w.index * 4;
    value = 0.0f;
    one = 1.0f;
    zero = 0.0f;
    /* matching device: the float is masked as a raw register, without a move to an integer variable. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    old = w.vector->quad;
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
    w.vector->quad = (u128)rest;

    Vec a = (Vec)rest, u = (Vec)(u128)up;
    if (equal((u128)rest, (u128)up)) {
        /* The direction is already up: use the plain axes, made from the constant vector. */
        /* matching device: the half-built axis keeps the register of the original. */
        register Pair half asm("$14") = __builtin_mips5900_pcpyud((Pair)(u128)0, (Pair)turned((Words)vecUnit));
        Words y = (Words)__builtin_mips5900_pcpyud(half, (Pair)(u128)0);
        Words x = turned(y);
        Words z = turned(x);
        self->row[0] = (u128)x;
        self->row[1] = (u128)y;
        self->row[2] = (u128)z;
        /* matching device: keeps the last two row stores in order. */
        asm("" : "=m"(self->row[3]) : "m"(self->row[2]));
        self->row[3] = withWKeep(position, 1.0f, half);
    } else {
        Vec x = normalized(cross(u, a));
        self->row[0] = (u128)x;
        self->row[1] = (u128)rest;
        Vec z = normalized(cross(a, x));
        self->row[2] = (u128)z;
        self->row[3] = withW(position, 1.0f);
    }
}
