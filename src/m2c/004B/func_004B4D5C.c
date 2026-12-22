#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9400;
extern s8 D_0072C8F8;
extern M2C_UNK *D_0072D1D0;

void func_004B4D5C(void *arg0, M2C_UNK **arg1) {
    M2C_UNK **var_a1;

    var_a1 = arg1;
    if (D_0072C8F8 == 0) {
        D_0072C8F8 = 1;
        D_0072D1D0 = &D_006A9400;
    }
    if (var_a1 == NULL) {
        var_a1 = &D_0072D1D0;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x30) = var_a1;
}
