// Sg2 (-O2): collects the handles (Sg2SlotHandle_fromIndex) of active entries (flag bit 0) of the 48-entry
// table D_0074B700 whose owner field matches; returns how many were written.
#include "common.h"
typedef struct Entry { u32 flags; s32 unk4; s32 unk8; s32 unkC; s32 owner; u8 pad[0xE8 - 0x14]; } Entry;
extern Entry D_0074B700[];
s32 Sg2SlotHandle_fromIndex(s32 i);



s32 Sg2Slot_listOfBank(s32 *out, s32 owner)
{
    s32 i;
    s32 n = 0;
    for (i = 0; i < 48; i++) {
        if ((D_0074B700[i].flags & 1) && D_0074B700[i].owner == owner) {
            out[n++] = Sg2SlotHandle_fromIndex(i);
        }
    }
    return n;
}
