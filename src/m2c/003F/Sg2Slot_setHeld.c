#include "common.h"

s32 Sg2SlotHandle_isValid();
s32 *Sg2SlotHandle_getSlot();

/* Marks a voice as held, so that it is released when the hold pedal of its channel goes up. */
void Sg2Slot_setHeld(s32 arg0) {
    s32 *temp_s1;

    temp_s1 = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        *temp_s1 |= 8;
    }
}
