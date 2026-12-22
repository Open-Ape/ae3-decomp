#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00181A40();                            /* extern */

void func_00181AE4(void *arg0) {
    if ((M2C_FIELD(arg0, s32 *, 0) != 0) && (M2C_FIELD(arg0, s32 *, 0x14) < 0)) {
        func_00181A40(arg0);
        M2C_FIELD(arg0, s32 *, 8) = 1;
    }
}
