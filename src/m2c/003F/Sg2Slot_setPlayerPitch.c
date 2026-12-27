#include "common.h"
#include "m2c_macros.h"

s32 Sg2SlotHandle_isValid();
s32 *Sg2SlotHandle_getSlot();

/* Changes the pitch factor that a voice has from its player, 4096 being normal. */
void Sg2Slot_setPlayerPitch(s32 arg0, s32 arg1) {
    s32 *temp_s1;

    temp_s1 = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        M2C_FIELD(temp_s1, s32 *, 0x34) = arg1;
        M2C_FIELD(temp_s1, s32 *, 0) |= 0x80;
    }
}
