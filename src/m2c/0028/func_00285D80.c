#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0051FD50();                       /* extern */
extern M2C_UNK D_0064AEF0;
extern s32 D_0064F6F0;
extern s8 D_0064F6F4;
extern s8 D_0073FBA0;
extern s32 D_0073FBB0;

s32 *func_00285D80(void) {
    s32 *temp_t7;
    s32 *var_v0;
    s32 temp_t6;
    s32 var_s1;
    s8 *var_s0;

    temp_t6 = D_0064F6F0;
    if (temp_t6 < 0x80) {
        goto block_5;
    }
    var_s1 = 1;
    var_s0 = &D_0073FBA0;
    D_0064F6F4 = 1;
    if (D_0073FBA0 != 0) {
        goto block_3;
    }
    func_0051FD50(&D_0073FBB0);
    D_0073FBA0 = 1;
block_3:
    var_v0 = &D_0073FBB0;
block_4:
    return var_v0;
block_5:
    D_0064F6F0 = temp_t6 + 1;
    temp_t7 = (s32 *)((u8 *)&D_0064AEF0 + (temp_t6 * 0x90));
    *temp_t7 = 0;
    var_v0 = temp_t7;
    goto block_4;
}
