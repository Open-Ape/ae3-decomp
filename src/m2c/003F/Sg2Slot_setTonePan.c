#include "common.h"
#include "m2c_macros.h"

s32 Sg2SlotHandle_isValid();
s32 *Sg2SlotHandle_getSlot();

/* Gives a voice the pan position of its tone, 64 being the middle. */
void Sg2Slot_setTonePan(s32 arg0, s32 arg1) {
    s32 *temp_s1;

    temp_s1 = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        M2C_FIELD(temp_s1, s32 *, 0x5C) = arg1;
        M2C_FIELD(temp_s1, s32 *, 0) |= 0x2000;
    }
}
