#include "common.h"

typedef struct {
    void *func;
    s32 unk4;
    s32 unk8;
    u8 pad[0x20 - 0xC];
    s32 unk20;
    s32 unk24;
    s32 unk28;
} SdPr2Slot;

extern char D_00746D28[];
extern s32 D_00746D70;
extern SdPr2Slot *sdpr2_getSlot(s32);
extern s32 sdpr2Pair_getStatus(s32);
extern s32 sdpr2Driver_setPitch(s32, s32);
extern s32 sdpr2Pair_stop(s32, s32);

s32 sdpr2Pair_update(void)
{
    s32 i;
    SdPr2Slot *slot;

    for (i = 0; i < 64; i++) {
        slot = sdpr2_getSlot(i);
        if (slot == NULL)
            return -1;
        if (slot->func != D_00746D28)
            continue;
        if (slot->unk4 == -1 && slot->unk8 == -1)
            continue;
        if (slot->unk28 == 2) {
            slot->unk28 = 1;
        } else if (slot->unk28 == 1) {
            sdpr2Driver_setPitch(slot->unk8, slot->unk20);
            slot->unk28 = 0;
        }
        if (sdpr2Pair_getStatus(i) != 0)
            continue;
        if (D_00746D70 == 1) {
            if (sdpr2Pair_stop(i, 1) == -1)
                return sdpr2Pair_stop(i, 1);
        }
        slot->unk4 = -1;
        slot->unk8 = -1;
        slot->unk28 = 0;
    }
    return 0;
}
