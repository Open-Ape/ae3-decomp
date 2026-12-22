#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0049DEA8(s32, s32);                    /* extern */

void *func_00162028(void *arg0, s32 arg1) {
    if (arg0 != arg1) {
        func_0049DEA8(arg0 + 0x50, arg1 + 0x50);
        M2C_FIELD(arg0, s32 *, 0x374) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), M2C_UNK (**)(void *), 0x10)(arg0);
    }
    return arg0;
}
