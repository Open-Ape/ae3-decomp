#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026FB54();                       /* extern */
s32 func_00270144();                      /* extern */
M2C_UNK **func_002716BC();                          /* extern */
void func_0036CC44(s32, s32, s32, s32);
s32 func_0036EDAC();   /* extern */
M2C_UNK func_0036EDE8();                         /* extern */
M2C_UNK func_00371388();                  /* extern */
M2C_UNK func_003713E0();             /* extern */
extern s32 D_00649910;
extern M2C_UNK D_006E9780;
extern M2C_UNK D_006E97A8;

void func_00237C90(void *arg0) {
    M2C_UNK **var_s3;
    s32 *var_s1;
    s32 temp_v0;
    s32 var_s0;
    void *var_s2;

    var_s2 = arg0;
    var_s1 = &D_00649910;
    var_s1 = &D_00649910;
    var_s3 = func_002716BC();
    temp_v0 = func_0036EDAC(0x10000, &D_006E97A8, &D_006E9780);
    var_s0 = temp_v0;
    func_0036CC44(M2C_FIELD(var_s2, s32 *, 0), M2C_FIELD(var_s2, s32 *, 4), temp_v0, 0x10000);
    func_0026FB54(&D_00649910);
    func_00371388(var_s3);
    func_003713E0(var_s3, var_s0 + func_00270144(&D_00649910, var_s0));
    func_0036EDE8(var_s0);
    return;
}
