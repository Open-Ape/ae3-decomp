#include "common.h"

/* Copy for derived classes: makes a bit mask of up to four kinds of objects, 0 for no kind; nobody calls it. */
void EntityKinds_constructFromFour_base(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    *arg0 = ((1 << arg1) | (1 << arg2) | (1 << arg3) | (1 << arg4)) & ~1;
}
