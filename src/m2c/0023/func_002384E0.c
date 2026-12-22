#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(); /* extern */
extern s32 D_006AE878[];
extern s8 D_0072D3F0;
extern s32 D_00772584;

s32 func_002384E0(s32 arg0) {
    s32 var_s0;

    var_s0 = arg0;
    if (D_0072D3F0 != 0) {
        goto block_2;
    }
    D_00772584 = -1;
    D_0072D3F0 = 1;
block_2:
    func_0035AB88(var_s0, D_006AE878[D_00772584]);
    return var_s0;
}
