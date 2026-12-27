/* Random numbers for the effects, four at once (effect_random.h). See effects_random.cpp. */
#include "game/player/vectors.h"

/*
 * A vector of four numbers from 0 up to 1, out of the generator of the vector unit. That one gives numbers from 1 up to 2; for
 * each lane the third one is taken.
 */
extern "C" Vec effects_randomVector()
{
    register f32 generator asm("R");
    Vec v;

    /* matching device: the loop that runs once keeps the constant of the last line behind this block. */
    for (;;) {
        v = __builtin_mips5900_vrnext(1, generator, v);
        v = __builtin_mips5900_vrnext(1, generator, v);
        v = __builtin_mips5900_vrnext(1, generator, v);
        v = __builtin_mips5900_vrnext(2, generator, v);
        v = __builtin_mips5900_vrnext(2, generator, v);
        v = __builtin_mips5900_vrnext(2, generator, v);
        v = __builtin_mips5900_vrnext(4, generator, v);
        v = __builtin_mips5900_vrnext(4, generator, v);
        v = __builtin_mips5900_vrnext(4, generator, v);
        v = __builtin_mips5900_vrnext(8, generator, v);
        v = __builtin_mips5900_vrnext(8, generator, v);
        v = __builtin_mips5900_vrnext(8, generator, v);
        break;
    }
    v = __builtin_mips5900_vaddf(15, v, -1.0f, v);
    return v;
}
