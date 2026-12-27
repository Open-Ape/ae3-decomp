#include "common.h"

typedef struct {
    void *func;
    s32 unk4;
    s32 unk8;
    u8 pad[0x28 - 0xC];
    s32 unk28;
} SdPr2Slot;

extern s32 D_00746D90(s32 arg0, s32 arg1);
extern s32 D_00746DD8;

extern SdPr2Slot *sdpr2_getSlot(s32);
extern s32 sdpr2Single_getStatus(s32);
extern s32 sdpr2Single_stop(s32, s32);

s32 sdpr2Single_update(void)
{
    s32 i;
    SdPr2Slot *slot;

    for (i = 0; i < 64; i++) {
        slot = sdpr2_getSlot(i);
        if (slot == NULL)
            return -1;
        if (slot->func == D_00746D90 && slot->unk4 != -1 && sdpr2Single_getStatus(i) == 0) {
            if (D_00746DD8 == 1) {
                if (sdpr2Single_stop(i, 1) == -1)
                    return sdpr2Single_stop(i, 1);
            }
            slot->unk4 = -1;
            slot->unk8 = -1;
            slot->unk28 = 0;
        }
    }
    return 0;
}
