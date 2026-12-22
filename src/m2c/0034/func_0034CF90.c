#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00208134();                            /* extern */

void func_0034CF90(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x150) == 0) {
        func_00208134();
        M2C_FIELD(arg0, u8 *, 0x150) = 1U;
    }
}
