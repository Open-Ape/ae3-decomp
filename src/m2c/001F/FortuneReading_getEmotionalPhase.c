#include "common.h"

s32 FortuneDate_getDaysUntil(s32, s32);

/* Angle in radians of the 28-day (emotional) biorhythm of a person today; the offset is added in days. */
f32 FortuneReading_getEmotionalPhase(s32 base, s32 index, f32 offset)
{
    double angle = (FortuneDate_getDaysUntil(base + index * 28 + 28, base) + offset) * 0.2243994623f;
    return (f32)(angle - (s32)(angle * 0.15915493866300567) * 6.2831854820251465);
}
