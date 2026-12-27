/* The part of knight.cpp that begins the catch of the knight. It is a file of its own because the order of its instructions is
 * only right without the first scheduling pass of the compiler (see build.flags). */
#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/knight.h"

inline KnightCatch::KnightCatch(KnightCostume *worn)
    : CatchAction(worn->player), knight(worn), updatesToSearch(0), updatesToRing(0)
{
    bool nothingYet = true;
    /* matching device: the number 1 is loaded twice, once for each field. */
    asm("" : "+r"(nothingYet));
    unknown_199 = nothingYet;
    shoves = true;
}

PlayerState *KnightCatch_create(KnightCostume *knight)
{
    return new KnightCatch(knight);
}
