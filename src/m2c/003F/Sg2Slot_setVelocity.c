#include "common.h"
#include "m2c_macros.h"

s32 Sg2SlotHandle_isValid();
s32 *Sg2SlotHandle_getSlot();

/* Sets the loudness of the key press of a voice, 0 to 127; also used with 0 to mute a channel. */
void Sg2Slot_setVelocity(s32 arg0, s32 arg1) {
    s32 *temp_s1;

    temp_s1 = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        M2C_FIELD(temp_s1, s32 *, 0x50) = arg1;
        M2C_FIELD(temp_s1, s32 *, 0) |= 0x1000;
    }
}
