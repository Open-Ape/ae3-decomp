#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00253F7C();                         /* extern */
M2C_UNK func_0025D618();                      /* extern */
M2C_UNK func_0025D738();             /* extern */
s32 func_0025D878();        /* extern */
s32 func_0025DEE4();                 /* extern */
M2C_UNK func_0025DF0C();             /* extern */
M2C_UNK func_00275C90();                  /* extern */
M2C_UNK func_002B4490();                  /* extern */
M2C_UNK func_0031AC14();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
void func_00534930();                     /* static */
extern s32 D_0064943C;

void func_00533D78(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;
    s32 temp_t7;

    var_s1 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0x140) == 0) {
        goto block_8;
    }
    func_00534930(arg0);
    func_0031AC14((u8 *)var_s1 + 0x60);
    var_s0 = M2C_FIELD(var_s1, M2C_UNK ***, 0x190);
    if (var_s0 == NULL) {
        goto block_3;
    }
    func_00275C90(var_s0);
    func_0041A3B0(var_s0);
block_3:
    temp_t7 = M2C_FIELD(var_s1, s32 *, 0x18C);
    M2C_FIELD(var_s1, M2C_UNK ***, 0x190) = NULL;
    if (temp_t7 < 0) {
        goto block_7;
    }
    var_s0 = (M2C_UNK **)((u8 *)var_s1 + 0x78);
    func_0025D878(var_s0, temp_t7, 1);
    if (func_0025DEE4(var_s0, M2C_FIELD(var_s1, s32 *, 0x18C)) == 0) {
        goto block_6;
    }
    func_0025DF0C(var_s0, M2C_FIELD(var_s1, s32 *, 0x18C));
block_6:
    func_0025D738(var_s0, M2C_FIELD(var_s1, s32 *, 0x18C));
    M2C_FIELD(var_s1, s32 *, 0x18C) = -1;
block_7:
    func_0025D618((u8 *)var_s1 + 0x78);
    func_002B4490(var_s1);
    func_00253F7C(D_0064943C);
    M2C_FIELD(var_s1, u8 *, 0x140) = 0U;
block_8:
    return;
}
