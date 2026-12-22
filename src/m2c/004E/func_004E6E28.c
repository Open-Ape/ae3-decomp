#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015A6C4();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_004E5C20();                      /* extern */
M2C_UNK func_004E5D5C();                      /* extern */
M2C_UNK func_004E5DBC();                      /* extern */
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006AE2A8;

void func_004E6E28(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006AE2A8;
    func_004E5DBC((u8 *)arg0 + 0x44);
    func_004E5D5C((u8 *)var_s0 + 0x40);
    func_004E5C20((u8 *)var_s0 + 0x3C);
    func_0015A6C4((u8 *)var_s0 + 0x38);
    *var_s0 = &D_006A5AE8;
    func_0041A3B0(var_s0);
    return;
}
