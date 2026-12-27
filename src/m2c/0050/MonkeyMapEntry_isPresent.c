#include "common.h"

extern u8 monkeyMap_isSecretMonkeyUnlocked(s32);

/* Says whether a monkey of the map exists in the present state of the game: always, from the second round on, or after
 * a password. */
s32 MonkeyMapEntry_isPresent(void *self, s32 filter, s32 skip)
{
    s32 index = ((s32 *)self)[10];
    filter &= 0xFF;
    skip &= 0xFF;
    if (index == 0)
        return 1;
    if (index == 1)
        return filter;
    if (skip)
        return 0;
    return monkeyMap_isSecretMonkeyUnlocked(index - 2);
}
