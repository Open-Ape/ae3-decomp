#include "common.h"
#include "m2c_macros.h"

s32 Sg2SlotHandle_isValid();
s32 *Sg2SlotHandle_getSlot();
extern s32 (*D_0072C610)(void *, s32, s32, s32);

/* Gives a voice the left and right volume of its player, 0 to 127. */
void Sg2Slot_setPlayerVolume(s32 arg0, s32 arg1, s32 arg2) {
    s32 *temp_s1;

    temp_s1 = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        M2C_FIELD(temp_s1, s32 *, 0x38) = arg1;
        M2C_FIELD(temp_s1, s32 *, 0x3C) = arg2;
        if ((M2C_FIELD(temp_s1, s32 *, 0x70) != -1) && (M2C_FIELD(temp_s1, s32 *, 0x74) != -1)) {
            M2C_FIELD(temp_s1, s32 *, 0) |= 0x1000;
        }
    }
}
