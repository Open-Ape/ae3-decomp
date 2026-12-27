#include "common.h"

extern s32 D_0074E280[];

s32 Sg2Slot_isBadIndex(u32);

/* Returns the present handle of a voice given by its number. */
s32 Sg2SlotHandle_fromIndex(s32 arg0)
{
    s32 *p;
    s32 r = Sg2Slot_isBadIndex(arg0);
    p = &D_0074E280[arg0];
    if (r != 0) {
        return -1;
    }
    return p[3];
}
