/* A function of texture.cpp in a file of its own: it does not match next to the others yet. */
#include "game/effects/texture.h"

struct LaneOf {
    VecWords *vector;
    s32 index;
};

/* One number of a vector, read and written with quadword shifts (see Lane in game/collision/geometry.h). */
static inline f32 readLane(VecWords vector, int index)
{
    VecWords shifted;
    f32 value;
    /* matching device: shifts the lane into the low word, with the three nops that the original has here. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(vector));
    /* matching device: the low word goes to the floating-point unit without a conversion. */
    __asm__("sll %0,%1,0" : "=r"(value) : "0"(shifted));
    return value;
}

static inline VecWords writeLane(VecWords vector, int index, s32 bits)
{
    VecPairs mask = (VecPairs)(u128)0xFFFFFFFF;
    VecPairs word;

    /* matching device: only the low word of the number. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(bits), "r"(mask));
    /* matching device: turns the word and the mask to the lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(word), "+r"(mask) : "r"(16 - index * 4));
    mask = __builtin_mips5900_pnor(mask, (VecPairs)(u128)0);
    return (VecWords)__builtin_mips5900_por(__builtin_mips5900_pand((VecPairs)vector, mask), word);
}

/* Moves everything that is drawn in depth: adds the share that the distance has of the whole depth to the z of the last row of
 * the projection. Nothing calls it. */
extern "C" void EffectGraphics_shiftDepth(EffectGraphics *self, f32 distance)
{
    VecWords &row = (VecWords &)self->projection.row[3].quad;
    VecWords old = row;
    union { f32 number; s32 bits; } depth;
    LaneOf from, to;

    distance /= self->depthEnd - self->depthStart;
    from.vector = &old;
    from.index = 2;
    depth.number = readLane(*from.vector, from.index) + distance;
    to = from;
    row = writeLane(*to.vector, to.index, depth.bits);
}
