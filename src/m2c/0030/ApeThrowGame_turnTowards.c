#include "common.h"
#include "m2c_macros.h"
f32 apeThrowGame_angleOfXY(f32, f32);

typedef long long v2di __attribute__((vector_size(16)));
static inline s128 EE_pcpyud(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b); }
/* matching device: read the low vector word */
static inline f32 EE_wordx(s128 a) { f32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(a)); return r; }
/* Returns the heading, in radians, after turning it by at most one step towards the direction from the first to the
 * second point. */
f32 ApeThrowGame_turnTowards(void *self, s128 from, s128 to, f32 heading, f32 step) {
    f32 target;
    f32 delta;
    f32 current;

    current = heading;
    if (heading >= 3.1415927f) {
        current = heading - 6.2831855f;
    }
    if (current <= -3.1415927f) {
        current += 6.2831855f;
    }
    target = apeThrowGame_angleOfXY(EE_wordx(EE_pcpyud(to, 0)) - EE_wordx(EE_pcpyud(from, 0)),
                           EE_wordx(to) - EE_wordx(from));
    delta = (target + 3.1415927f) - (current + 3.1415927f);
    if (fabsf(delta) > 3.1415927f) {
        if (delta >= 0.0f) {
            delta -= 6.2831855f;
        } else {
            delta += 6.2831855f;
        }
    }

    if (step <= fabsf(delta)) {
        /* One variable holds the difference, the capped turn and the new heading (retail keeps all three in f1). */
        if (delta >= 0.0f) {
            delta = step;
        } else {
            delta = -step;
        }
        delta = delta + current;
        if (delta >= 3.1415927f) {
            delta -= 6.2831855f;
        }
        if (delta <= -3.1415927f) {
            delta += 6.2831855f;
        }
        return delta;
    }
    return target;
}
