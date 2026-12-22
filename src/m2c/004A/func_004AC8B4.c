#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8810;
extern s8 D_0072D188;
extern M2C_UNK *D_0072D198;

void func_004AC8B4(void *arg0, M2C_UNK **arg1) {
    M2C_UNK **var_a1;

    var_a1 = arg1;
    if (D_0072D188 == 0) {
        D_0072D188 = 1;
        D_0072D198 = &D_006A8810;
    }
    if (var_a1 == NULL) {
        var_a1 = &D_0072D198;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 8) = var_a1;
}
