#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                  /* extern */
void func_00512228();                 /* static */
extern M2C_UNK D_006AF538;
extern M2C_UNK D_006AF5B0;

void func_00513174(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006AF538;
    func_00512228((u8 *)arg0 + 0x30);
    *var_s0 = &D_006AF5B0;
    func_0041A3B0(var_s0);
    return;
}
