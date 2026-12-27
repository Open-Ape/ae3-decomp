#include "common.h"

/* Makes a bit mask of up to four kinds of objects, 0 for no kind; used to say which kinds keep running or are removed. */
void EntityKinds_constructFromFour(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    *arg0 = ((1 << arg1) | (1 << arg2) | (1 << arg3) | (1 << arg4)) & ~1;
}
