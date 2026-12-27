#include "common.h"
#include "m2c_macros.h"

s32 Sg2SlotHandle_isValid();
s32 *Sg2SlotHandle_getSlot();

/* Gives a voice the volume of its sound bank, 0 to 127; it counts for sound effects only. */
void Sg2Slot_setBankVolume(s32 arg0, s32 arg1) {
    s32 *temp_s1;

    temp_s1 = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        M2C_FIELD(temp_s1, s32 *, 0x40) = arg1;
        if ((M2C_FIELD(temp_s1, s32 *, 0x70) != -1) && (M2C_FIELD(temp_s1, s32 *, 0x74) != -1)) {
            M2C_FIELD(temp_s1, s32 *, 0) |= 0x1000;
        }
    }
}
