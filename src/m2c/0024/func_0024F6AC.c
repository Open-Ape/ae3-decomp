#include "common.h"
#include "m2c_macros.h"

s32 func_001DA880();         /* extern */
M2C_UNK func_001DB164();           /* extern */
M2C_UNK func_001DB6A4();            /* extern */
M2C_UNK func_001DB798();                   /* extern */
M2C_UNK func_0049A688();                   /* extern */
extern s8 D_0072C7A0;
extern s8 D_00771798;

s32 func_0024F6AC(M2C_UNK *arg0) {
    M2C_UNK *var_s1;
    s8 *var_s0;

    var_s1 = arg0;
    var_s0 = &D_0072C7A0;
    func_0024F5F8(arg0, 1);
    if (D_0072C7A0 != 0) {
        goto block_2;
    }
    func_0049A688(&D_00771798);
    D_0072C7A0 = 1;
block_2:
    var_s0 = &D_00771798;
    var_s0 = &D_00771798;
    func_001DB164(&D_00771798, (u8 *)var_s1 + 4, M2C_FIELD(var_s1, s32 *, 0));
    func_001DA880(&D_00771798, M2C_FIELD(var_s1, s32 *, 4), 1, 0);
    func_001DB6A4(&D_00771798, M2C_FIELD(var_s1, s32 *, 4), (u8 *)var_s1 + 8);
    func_001DB798(&D_00771798, M2C_FIELD(var_s1, s32 *, 4));
    return 1;
}
