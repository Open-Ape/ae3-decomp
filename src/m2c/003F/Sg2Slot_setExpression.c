#include "common.h"
#include "m2c_macros.h"

s32 Sg2SlotHandle_isValid();
s32 *Sg2SlotHandle_getSlot();

/* Stores the plain expression value of the channel in the voice; the volume calculation uses the combined note volume
 * instead. */
void Sg2Slot_setExpression(s32 arg0, s32 arg1) {
    s32 *temp_s1;

    temp_s1 = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        M2C_FIELD(temp_s1, s32 *, 0x4C) = arg1;
        M2C_FIELD(temp_s1, s32 *, 0) |= 0x1000;
    }
}
