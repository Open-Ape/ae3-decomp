#include "common.h"
#include "m2c_macros.h"

s32 Sg2SlotHandle_toIndex();
s32 Sg2SlotHandle_isValid();
s32 *Sg2SlotHandle_getSlot();
extern s32 (*D_0072C610)(void *, s32, s32, s32);

/* Sets where in sound memory the sample of a voice begins. */
void Sg2Slot_setSampleAddress(s32 arg0, s32 arg1) {
    s32 *temp_s1;

    temp_s1 = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        M2C_FIELD(temp_s1, s32 *, 0x68) = arg1;
        Sg2Iop_queueCommand(3, Sg2SlotHandle_toIndex(arg0), arg1, 0);
    }
}
