#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035E8D0(M2C_UNK *);                   /* extern */
extern M2C_UNK D_00742C48;

void func_0035F3B4(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg1 ^ 0xFFFF;
    if ((temp_s0 | (arg0 ^ 1)) == 0) {
        func_0035E8D0(&D_00742C48);
    }
    if ((temp_s0 | arg0) == 0) {
        func_0035EA2C(&D_00742C48);
    }
}
