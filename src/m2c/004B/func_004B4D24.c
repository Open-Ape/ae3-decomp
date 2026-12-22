#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8A80;
extern s8 D_0072C8D8;
extern M2C_UNK *D_0072D0A0;

void func_004B4D24(void *arg0, M2C_UNK **arg1) {
    M2C_UNK **var_a1;

    var_a1 = arg1;
    if (D_0072C8D8 == 0) {
        D_0072C8D8 = 1;
        D_0072D0A0 = &D_006A8A80;
    }
    if (var_a1 == NULL) {
        var_a1 = &D_0072D0A0;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x2C) = var_a1;
}
