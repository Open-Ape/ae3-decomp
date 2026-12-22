#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8898;
extern s8 D_0072CCC0;
extern M2C_UNK *D_0072CDD0;

void func_004ABB8C(void *arg0, M2C_UNK **arg1) {
    M2C_UNK **var_a1;

    var_a1 = arg1;
    if (D_0072CCC0 == 0) {
        D_0072CCC0 = 1;
        D_0072CDD0 = &D_006A8898;
    }
    if (var_a1 == NULL) {
        var_a1 = &D_0072CDD0;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 8) = var_a1;
}
