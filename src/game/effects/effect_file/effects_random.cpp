/*
 * Random numbers for the effects (effect_random.h). The effects have a generator of their own, so they do not change the numbers
 * that the rest of the game draws. The Japanese version does not have these functions; it uses the generator of the game.
 */
#include "common.h"

struct RandomGenerator;

extern "C" {
extern char D_00731438;                     /* 1 as soon as the generator is constructed */
extern char D_00731440[];                   /* the generator */
void Random_construct(RandomGenerator *);      /* constructor */
f32 Random_nextFloat(RandomGenerator *);       /* the next number, from 0 up to 1 */

/* A number from 0 up to 1. */
f32 effects_random()
{
    if (D_00731438 == 0) {
        Random_construct((RandomGenerator *)D_00731440);
        D_00731438 = 1;
    }
    return Random_nextFloat((RandomGenerator *)D_00731440);
}
}
