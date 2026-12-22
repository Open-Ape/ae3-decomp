#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038D4FC();                            /* extern */

void func_002B4490(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x1C) != 0) {
        func_0038D4FC(arg0);
        M2C_FIELD(arg0, u8 *, 0x1C) = 0U;
    }
}
