#include "common.h"
#include "m2c_macros.h"

/* Switches the trigger of a rope at once, unless it is locked; switching off also restarts the 0.2 seconds in which
 * touches do not count. */
void RopeTrigger_set(void *arg0, s32 arg1) {
    u8 temp_a1;

    temp_a1 = arg1 & 0xFF;
    if (M2C_FIELD(arg0, u8 *, 0x15) == 0) {
        M2C_FIELD(arg0, u8 *, 0x14) = temp_a1;
        if (temp_a1 == 0) {
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s32 *, 0x2E4) = 0;
        }
        M2C_FIELD(arg0, u8 *, 4) = (u8) M2C_FIELD(arg0, u8 *, 0x14);
    }
}
