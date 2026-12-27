#include "common.h"
#include "m2c_macros.h"

f32 FortuneReading_getIntellectualPhase(s32, s32, f32);
f32 fastSin(f32);

/* Value of the 33-day (intellectual) biorhythm of a person today, from -1 to 1. */
f32 FortuneReading_getIntellectualLevel(s32 base, s32 index, f32 offset) {
    return fastSin(FortuneReading_getIntellectualPhase(base, index, offset));
}
