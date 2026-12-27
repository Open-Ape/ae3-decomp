#include "common.h"

typedef struct {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 unk4[2];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 pad18[0xE8 - 0x18];
} Sg2Entry;

extern Sg2Entry D_0074B700[];
s32 Sg2SlotHandle_fromIndex(s32 arg0);




/* Collects the active voices of one channel or effect program of a sound bank and returns their number; nothing calls
 * this. */
s32 Sg2Slot_listOfBankChannel(s32 *out, s32 arg1, s32 arg2) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 0x30; i++) {
        if ((D_0074B700[i].flags & 1) && D_0074B700[i].unk10 == arg1 && D_0074B700[i].unk14 == arg2) {
            out[count] = Sg2SlotHandle_fromIndex(i);
            count++;
        }
    }
    return count;
}
