#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024FA04();          /* extern */

u8 func_00250318(void *arg0, s32 arg1) {
    if (arg1 & 0xFF) {
        func_0024FA04(arg0, 1);
    }
    return M2C_FIELD(arg0, s32 *, 0x2C) == M2C_FIELD(arg0, s32 *, 0x1C);
}
