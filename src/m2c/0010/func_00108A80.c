#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
s32 func_002216C0();                                /* extern */
extern s32 D_0064991C;

s32 func_00108A80(s128 *arg0) {
    s32 var_t7;

    var_t7 = 0;
    if (func_002216C0(arg0) != 0) {
        var_t7 = D_0064991C == 6;
    }
    return var_t7;
}
