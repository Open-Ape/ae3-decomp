#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

extern v4sf D_00697D30;
/* matching device: reload the seed address for the masked write. */
extern v4sf savedSeed asm("D_00697D30");

/* Returns a vector whose four parts are random numbers from 0 to 1. */
v4sf randomVectorZeroToOne(void)
{
    f32 state;
    v4sf r;
    v4sf seed[1];

    seed[0] = D_00697D30;

    state = __builtin_mips5900_vrinit(seed[0], 1);
    /* matching device: one pass keeps the seed in vf2 during the twelve advances. */
    for (;;) {
        r = __builtin_mips5900_vrnext(1, state, r);
        r = __builtin_mips5900_vrnext(1, state, r);
        r = __builtin_mips5900_vrnext(1, state, r);
        r = __builtin_mips5900_vrnext(2, state, r);
        r = __builtin_mips5900_vrnext(2, state, r);
        r = __builtin_mips5900_vrnext(2, state, r);
        r = __builtin_mips5900_vrnext(4, state, r);
        r = __builtin_mips5900_vrnext(4, state, r);
        r = __builtin_mips5900_vrnext(4, state, r);
        r = __builtin_mips5900_vrnext(8, state, r);
        r = __builtin_mips5900_vrnext(8, state, r);
        r = __builtin_mips5900_vrnext(8, state, r);
        break;
    }
    savedSeed = __builtin_mips5900_vrget(1, state, seed[0]);
    return __builtin_mips5900_vaddf(15, r, -1.0f, r);
}
