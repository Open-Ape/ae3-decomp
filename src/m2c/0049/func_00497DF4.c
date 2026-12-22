#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015A6C4();                      /* extern */
s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK **func_00497E7C();                          /* static */
extern M2C_UNK D_006A5A08;
extern M2C_UNK D_006A5A50;
extern M2C_UNK D_006A5AC0;
extern M2C_UNK D_006A5AE8;

void func_00497DF4(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    M2C_UNK *var_s1;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5A08;
    var_s1 = &D_006A5AC0;
    var_s1 = &D_006A5AC0;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &D_006A5A50;
    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0x14) = &D_006A5AC0;
    func_00497E7C();
    M2C_FIELD(var_s0, M2C_UNK **, 0x10) = &D_006A5AC0;
    M2C_FIELD(var_s0, M2C_UNK **, 0xC) = &D_006A5AC0;
    func_0015A6C4((u8 *)var_s0 + 8);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006A5AE8;
    func_0041A3B0(var_s0);
    return;
}
