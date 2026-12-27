#include "common.h"

/* Sg2 sound engine: Sg2Slot_setFrozen and the function after it, Sg2Slot_setChannelPitch
   (same shape: look up the current voice/track block, then set a field and the 0x80 "changed" flag). */

s32 *Sg2SlotHandle_getSlot(s32);
s32 Sg2SlotHandle_isValid(s32);

void Sg2Slot_setFrozen(s32 arg0, s32 arg1) {
    s32 *p = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        if (arg1) {
            *p |= 0x4000;
        } else {
            *p &= ~0x4000;
        }
        *p |= 0x80;
    }
}

void Sg2Slot_setChannelPitch(s32 arg0, s32 arg1) {
    s32 *p = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        p[0x78 / 4] = arg1;
        *p |= 0x80;
    }
}
