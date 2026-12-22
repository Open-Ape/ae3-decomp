#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004159F8(M2C_UNK *);                   /* extern */
extern M2C_UNK D_00729008;

void *func_00626CB0(void **arg0, u32 arg1) {
    void *var_v0;

    var_v0 = *arg0;
    if ((u32) M2C_FIELD(var_v0, u32 *, -0xC) < arg1) {
        func_004159F8(&D_00729008);
        var_v0 = *arg0;
    }
    return var_v0 + arg1;
}
