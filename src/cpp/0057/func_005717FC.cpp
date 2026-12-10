#include "common.h"
#include "placeholder.h"
#include "mmi.h"

extern s128 D_00707E90;

extern "C" u8 *func_005717FC(u8 *arg0, s128 arg1) {
    u8 *var_2;

    var_2 = arg0 + 0x58;
    if ((FIELD(arg0, s32, 0x60) == 0) || (EQ128(arg1, D_00707E90) == 0)) {
        var_2 = 0;
    }
    return var_2;
}
