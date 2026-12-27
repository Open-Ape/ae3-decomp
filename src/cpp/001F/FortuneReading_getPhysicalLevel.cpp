#include "common.h"

extern "C" f32 FortuneReading_getPhysicalPhase(s32, s32, f32);
extern "C" f32 fastSin(f32);

/* Value of the 23-day (physical) biorhythm of a person today, from -1 to 1. */
extern "C" f32 FortuneReading_getPhysicalLevel(s32 base, s32 index, f32 offset) {
    return fastSin(FortuneReading_getPhysicalPhase(base, index, offset));
}
