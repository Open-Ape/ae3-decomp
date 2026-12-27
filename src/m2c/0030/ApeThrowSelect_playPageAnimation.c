#include "common.h"

static inline s8 *bytes(void *p)
{
    return (s8 *)p;
}

/* Starts the animation that brings in the page of the athletes or of the hammers, or plays it backwards when the page
 * is left. */
void ApeThrowSelect_playPageAnimation(void *self, s32 index, s32 flags)
{
    s32 value;
    s32 second;
    s32 first;
    int step;
    s32 i;
    void *entry;
    void *base;

    step = 1;
    value = (flags & 0xFF) ? -step : 1;
    if (index == 0) {
        *((s32 *) (bytes(self) + 0x2C4)) = value;
    } else {
        *((s32 *) (bytes(self) + 0x2C8)) = value;
    }
    i = 0;
    second = 0x18;
    first = 4;
    {
        s32 initial = value;
        *((s32 *) (bytes(self + index * 0x508) + 0x7C8)) = initial;
    }
    do {
        if (i == 1) {
            entry = self + index * 0x508;
            *((s32 *) (bytes(entry) + 0x7D0)) = value;
            if ((*(*((s32 **) (bytes(self) + 0x1C30)))) == 2) {
                *((s32 *) (bytes(entry) + 0x7E4)) = value;
            }
        } else {
            base = (self + index * 0x508) + 0x748;

            *((s32 *) (bytes((void *)(first + (u32)base)) + 0x80)) = 0;
            if ((*(*((s32 **) (bytes(self) + 0x1C30)))) == 2) {
                *((s32 *) (bytes((void *)(second + (u32)base)) + 0x80)) = 0;
            }
        }
        i += step;
        second += 4;
        first += 4;
    } while (i < 5);
    *((s32 *) (bytes(self + index * 0x508) + 0x11D8)) = value;
}
