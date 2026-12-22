#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00415388(s32);                         /* extern */
M2C_UNK func_00625DF8(void *, s32);                 /* extern */
extern s32 D_00728A58;
extern s32 D_00728A64;

void func_00625D88(void *arg0, s32 arg1) {
    s32 var_t7;

    func_00415388(arg0 + 8);
    func_00625DF8(arg0, arg0 + 0xB0);
    M2C_FIELD(arg0, s32 *, 0xB4) = 0;
    M2C_FIELD(arg0, s8 *, 0xB8) = 0;
    M2C_FIELD(arg0, s8 *, 0xB9) = 0;
    M2C_FIELD(arg0, s32 *, 0xBC) = 0;
    M2C_FIELD(arg0, s32 *, 0xC0) = arg1;
    if (arg1 != 0) {
        var_t7 = D_00728A64;
    } else {
        var_t7 = D_00728A58;
    }
    M2C_FIELD(arg0, s32 *, 0xC4) = var_t7;
}
