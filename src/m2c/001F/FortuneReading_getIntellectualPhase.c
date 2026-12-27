#include "common.h"

extern double D_006DD040, D_006DD048;
s32 FortuneDate_getDaysUntil(s32, s32);

/* Angle in radians of the 33-day (intellectual) biorhythm of a person today; the offset is added in days. */
f32 FortuneReading_getIntellectualPhase(s32 base, s32 index, f32 offset)
{
    double angle = (FortuneDate_getDaysUntil(base + index * 28 + 28, base) + offset) * 0.1903995425f;
    return (f32)(angle - (s32)(angle * D_006DD040) * D_006DD048);
}
