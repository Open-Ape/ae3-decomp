#include "common.h"
#include "m2c_macros.h"

void *func_00263154(void *arg0, s32 arg1) {
    void *var_v0;

    var_v0 = arg0 + 0x70;
    if (arg1 != 0xFFFF) {
        var_v0 = M2C_FIELD(arg0, u8 **, 0x5C) + (arg1 * 0x30);
    }
    return var_v0;
}
