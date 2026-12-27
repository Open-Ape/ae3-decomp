#include "common.h"

s32 Sg2SlotHandle_isValid(s32 arg0);
s32 *Sg2SlotHandle_getSlot(s32 arg0);
s32 Sg2SlotHandle_toIndex(s32 arg0);
s32 Sg2Slot_isGoodIndex(u32 arg0);
void Sg2Slot_disableReverb(u32 arg0, s32 arg1);
void Sg2Slot_removeFromCommandTenMask(u32 arg0, s32 arg1);
s32 D_0072C678;

void Sg2Slot_activate(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (Sg2SlotHandle_isValid(arg1)) {
        s32 *p = Sg2SlotHandle_getSlot(arg1);
        s32 ch;
        s32 n;
        n = D_0072C678;
        p[2] = n;
        p[1] = arg0;
        p[3] = arg2;
        p[4] = arg3;
        p[5] = arg4;
        p[6] = arg5;
        p[0] = 1;
        D_0072C678 = n + 1;
        ch = Sg2SlotHandle_toIndex(arg1);
        if (Sg2Slot_isGoodIndex(ch)) {
            Sg2Slot_disableReverb(ch >= 24, ch < 24 ? 1 << ch : 1 << (ch - 24));
            Sg2Slot_removeFromCommandTenMask(ch >= 24, ch < 24 ? 1 << ch : 1 << (ch - 24));
        }
    }
}
