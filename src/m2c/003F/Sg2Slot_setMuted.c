#include "common.h"

s32 Sg2SlotHandle_isValid();
s32 *Sg2SlotHandle_getSlot();

/* Mutes a voice or makes it audible again without ending it. */
void Sg2Slot_setMuted(s32 arg0, s32 arg1) {
    s32 *temp_s1;

    temp_s1 = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        if (arg1 != 0) {
            *temp_s1 |= 0x8000;
        } else {
            *temp_s1 &= ~0x8000;
        }
        *temp_s1 |= 0x1000;
    }
}
