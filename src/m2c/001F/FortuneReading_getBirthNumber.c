#include "common.h"

s32 FortuneReading_reduceNumber(void *, s32);

/* Calculates the number of numerology that belongs to a birthday; it is used to look up how well two persons fit. */
s32 FortuneReading_getBirthNumber(void *a, s32 *v) {
    s32 x = FortuneReading_reduceNumber(a, v[0]);
    s32 y = FortuneReading_reduceNumber(a, v[1]);
    s32 z = FortuneReading_reduceNumber(a, v[2]);
    return FortuneReading_reduceNumber(a, x + y + z);
}
