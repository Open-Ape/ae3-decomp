#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00165220();                      /* extern */
M2C_UNK func_0033C0E8();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B2A60;

void func_00332DFC(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B2A60;
    func_00165220((u8 *)arg0 + 0xE0);
    func_0033C0E8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
