#include "common.h"

typedef struct {
    void *func;
    s32 unk4;
    s32 unk8;
    u8 pad[0x28 - 0xC];
    s32 unk28;
} SdPr2Slot;

extern SdPr2Slot *sdpr2_getSlot(s32);
extern s32 sdpr2Driver_stop(s32, s32);
extern char D_00746D90[];

s32 sdpr2Single_stopAll(s32 arg0)
{
    s32 i;
    SdPr2Slot *slot;

    for (i = 0; i < 64; i++) {
        slot = sdpr2_getSlot(i);
        if (slot == NULL)
            return -1;
        if (slot->func == D_00746D90 && slot->unk4 != -1) {
            if (sdpr2Driver_stop(slot->unk4, arg0) == -1)
                return sdpr2Driver_stop(slot->unk4, arg0);
            slot->unk28 = 0;
            slot->unk4 = -1;
            slot->unk8 = -1;
        }
    }
    return 0;
}
