#include "common.h"
#include "m2c_macros.h"

/* Lowers the number of this line by one step, but not below its lowest value. */
void DebugMenuItemInt_decrease(void *arg0) {
    s32 *temp_t5;
    s32 temp_t6;
    s32 temp_t7;

    temp_t5 = M2C_FIELD(arg0, s32 **, 8);
    temp_t7 = *temp_t5 - M2C_FIELD(arg0, s32 *, 0x14);
    *temp_t5 = temp_t7;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_t7 < temp_t6) {
        *temp_t5 = temp_t6;
    }
}
