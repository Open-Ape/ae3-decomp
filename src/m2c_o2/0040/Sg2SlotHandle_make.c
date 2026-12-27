#include "common.h"

s32 Sg2Slot_isBadIndex(u32);
extern s32 D_0074E280[];

/* Makes a new unique handle for a voice, which makes older handles of the same voice invalid. */
s32 Sg2SlotHandle_make(s32 arg0) {
    s32 n;

    if (Sg2Slot_isBadIndex(arg0) != 0) {
        return -1;
    }
    n = D_0074E280[0];
    D_0074E280[0] = n + 1;
    return (n << D_0074E280[1]) | arg0;
}
