#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);  /* extern */
extern M2C_UNK D_006EB110;
extern M2C_UNK D_006EB158;

void func_0024D438(s32 arg0, s32 arg1, M2C_UNK *arg2) {
    M2C_UNK *var_a2;

    var_a2 = arg2;
    if (var_a2 == NULL) {
        var_a2 = &D_006EB158;
    }
    func_0036EDAC(arg1, var_a2, &D_006EB110);
}
