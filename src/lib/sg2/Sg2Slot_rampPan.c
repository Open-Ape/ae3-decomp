#include "common.h"
#include "m2c_macros.h"

s32 Sg2SlotHandle_isValid(s32);
s32 *Sg2SlotHandle_getSlot();

void Sg2Slot_rampPan(s32 arg0, f32 fparg0, f32 fparg1) {
    s32 *temp_s1;

    temp_s1 = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        M2C_FIELD(temp_s1, f32 *, 0xC0) = fparg0;
        M2C_FIELD(temp_s1, f32 *, 0xBC) = fparg1;
        M2C_FIELD(temp_s1, s32 *, 0) |= 0x40;
    }
}
