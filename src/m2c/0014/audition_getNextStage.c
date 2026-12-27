#include "common.h"

extern u8 D_00730CD0[];

/* Looks for the next stage with a caught monkey and returns its number, or -1 if there is none. */
s32 audition_getNextStage(s32 i)
{
    for (++i; i < 22; ++i) {
        if (D_00730CD0[i])
            return i;
    }
    return -1;
}
