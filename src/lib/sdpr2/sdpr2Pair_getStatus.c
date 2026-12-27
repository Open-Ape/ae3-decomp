#include "common.h"

typedef struct {
    void *func;
    s32 unk4;
    s32 unk8;
    u8 pad[0x28 - 0xC];
    s32 unk28;
} SdPr2Slot;

extern SdPr2Slot *sdpr2_getSlot(s32);
extern s32 sdpr2Driver_getStatus(s32);

static inline s32 CheckRange(s32 v, s32 min, s32 max)
{
    if (v < min)
        return -1;
    if (v > max)
        return -1;
    return 0;
}

s32 sdpr2Pair_getStatus(s32 i)
{
    SdPr2Slot *slot;
    s32 r1, r2;

    if (CheckRange(i, 0, 63) == -1)
        return CheckRange(i, 0, 63);
    slot = sdpr2_getSlot(i);
    if (slot == NULL)
        return -1;
    if (slot->unk4 == -1 && slot->unk8 == -1)
        return 0;
    r1 = sdpr2Driver_getStatus(slot->unk4);
    r2 = sdpr2Driver_getStatus(slot->unk8);
    if (r1 == -1 && r2 == -1)
        return -1;
    if (r1 == 0 && r2 != 0)
        return r2;
    return r1;
}
