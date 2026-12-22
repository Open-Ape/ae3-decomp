#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A86B8;
extern M2C_UNK *D_0072D068;
extern s8 D_0072D1C0;

void func_004AEE48(void *arg0, M2C_UNK **arg1) {
    M2C_UNK **var_a1;

    var_a1 = arg1;
    if (D_0072D1C0 == 0) {
        D_0072D1C0 = 1;
        D_0072D068 = &D_006A86B8;
    }
    if (var_a1 == NULL) {
        var_a1 = &D_0072D068;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 8) = var_a1;
}
