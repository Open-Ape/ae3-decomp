#include "common.h"

s32 Sg2SlotHandle_isValid();
s32 *Sg2SlotHandle_getSlot();

/* Marks a voice of a sound effect with a flag whose use is open. */
void Sg2Slot_setFlag4(s32 arg0) {
    s32 *temp_s1;

    temp_s1 = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        *temp_s1 |= 4;
    }
}
