#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8F08;
extern M2C_UNK *D_0072CF58;
extern s8 D_0072D380;

void func_004B646C(void *arg0, M2C_UNK **arg1) {
    M2C_UNK **var_a1;

    var_a1 = arg1;
    if (D_0072D380 == 0) {
        D_0072D380 = 1;
        D_0072CF58 = &D_006A8F08;
    }
    if (var_a1 == NULL) {
        var_a1 = &D_0072CF58;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 8) = var_a1;
}
