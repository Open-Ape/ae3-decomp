#include "common.h"

s32 Sg2Slot_isGoodIndex(u32 arg0);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 mask;
    s32 ids[1];
} D_0074E280_t;

extern D_0074E280_t D_0074E280;

/* Returns the number of the voice that a handle stands for, or -1 if the voice has been given to somebody else since. */
s32 Sg2SlotHandle_toIndex(s32 arg0) {
    s32 idx;

    if (arg0 < 0) {
        return -1;
    }
    idx = arg0 & D_0074E280.mask;
    if (Sg2Slot_isGoodIndex(idx) == 0) {
        return -1;
    }
    if (D_0074E280.ids[idx] != arg0) {
        return -1;
    }
    return idx;
}
