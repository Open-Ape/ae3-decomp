#include "common.h"
#include "m2c_macros.h"

s32 func_00588F24(void *arg0, void *arg1) {
    s32 temp_a1;

    if ((M2C_FIELD(arg0, u8 *, 0x60) == 0) && ((temp_a1 = M2C_FIELD(arg1, s32 *, 0x48), (temp_a1 == 3)) || (temp_a1 == 6))) {
        return 0;
    }
    return 1;
}
