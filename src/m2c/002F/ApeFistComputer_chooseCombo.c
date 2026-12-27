#include "common.h"

extern u8 gameRandom[];

f32 ApeFistChar_getOpponentDistance(void *);
s32 Random_int(void *, s32, s32);

/* Picks an attack sequence for the present distance to the opponent, starting at a random place of the list; returns
 * its index. */
s32 ApeFistComputer_chooseCombo(void *self, f32 **ranges, s32 count)
{
    s32 found = -1;
    s32 nearest = 0;
    f32 t = ApeFistChar_getOpponentDistance(self);
    s32 i = Random_int(gameRandom, 0, count);
    s32 n;

    for (n = 0; n < count; n++) {
        if (ranges[i][0] <= t && t <= ranges[i][1]) {
            found = i;
            break;
        }
        if (__builtin_fabsf(ranges[i][1] - t) < __builtin_fabsf(ranges[nearest][1] - t))
            nearest = i;
        i++;
        if (i >= count)
            i = 0;
    }
    if (found == -1)
        found = nearest;
    return found;
}
