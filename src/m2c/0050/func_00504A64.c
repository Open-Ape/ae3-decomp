#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001CDE84();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006AEEB0;
extern M2C_UNK D_006AF010;

void func_00504A64(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006AEEB0;
    func_001CDE84((u8 *)arg0 + 0xC);
    *var_s0 = &D_006AF010;
    func_0041A3B0(var_s0);
    return;
}
