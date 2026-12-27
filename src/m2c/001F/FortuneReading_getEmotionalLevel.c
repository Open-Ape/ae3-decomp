#include "common.h"

f32 FortuneReading_getEmotionalPhase(s32, s32, f32);
f32 fastSin(f32);

/* Value of the 28-day (emotional) biorhythm of a person today, from -1 to 1. */
f32 FortuneReading_getEmotionalLevel(s32 arg0, s32 arg1, f32 argf0) {
    return fastSin(FortuneReading_getEmotionalPhase(arg0, arg1, argf0));
}
