#include "common.h"

/* Finds the place from 0 to 4 that a throw of this distance takes in the ranking, or -1 if it is too short. */
int ApeThrowRanking_findPlace(u8 *self, float bound)
{
    int i = 0;
loop:
    {
        u8 *p = self + i * 8;
        if (*(float *)(p + 12) < bound)
            return i;
        i++;
    }
    if (i < 5)
        goto loop;
    return -1;
}
