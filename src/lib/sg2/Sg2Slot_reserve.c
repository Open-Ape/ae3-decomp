#include "common.h"

s32 Sg2SlotHandle_toIndex(s32 arg0);
s32 *Sg2SlotHandle_getSlot(s32 arg0);
s32 Sg2SlotHandle_isValid(s32 arg0);
s32 Sg2Slot_setType(s32 arg0, s32 arg1);
s32 D_0072C678;

void Sg2Slot_reserve(s32 arg0, s32 arg1) {
    s32 a = Sg2SlotHandle_toIndex(arg1);
    s32 *p = Sg2SlotHandle_getSlot(arg1);
    if (Sg2SlotHandle_isValid(arg1)) {
        Sg2Slot_setType(arg0, a);
        s32 v = D_0072C678;
        p[2] = v;
        D_0072C678 = v + 1;
    }
}
