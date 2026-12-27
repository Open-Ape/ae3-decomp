#include "common.h"

struct Name { u128 a, b; };
extern "C" s32 sound_play(const Name &);
typedef int Words __attribute__((mode(V4SI)));
typedef short Halves __attribute__((mode(V8HI)));

/* matching device: reduce the packed word comparisons to a scalar flag. */
static inline bool isZero(u128 v)
{
    Words eq = __builtin_mips5900_pceqw((Words)v, (Words)(u128)0);
    Halves h = __builtin_mips5900_ppach((Halves)(u128)0, (Halves)(u128)eq);
    /* matching device: keep the mask in t7 so the EE zero test uses all four lanes. */
    register u64 difference asm("t7");
    /* matching device: invert the four packed comparison results together. */
    __asm__("nor %0,$0,%1" : "=r"(difference) : "r"(h));

    register u64 wide asm("t7") = difference == 0;
    register s32 ok asm("t7");
    return ok;
}

/* Plays a sound without a place in the stage; does nothing for an empty name, so that settings of objects may leave it
 * out. */
extern "C" void playSoundIfNamed(const Name &src)
{
    Name copy;
    /* matching device: keep the default value as a separate local for the EE frame. */
    Name zero;
    zero.a = 0;
    zero.b = 0;
    copy = src;
    int empty = isZero(copy.a) && isZero(copy.b);
    if (!(u8)empty)
        sound_play(copy);
}
