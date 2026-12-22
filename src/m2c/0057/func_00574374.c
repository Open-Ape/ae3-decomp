#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00315C40();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B1580;

void func_00574374(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B1580;
    func_00315C40((u8 *)arg0 + 0x30);
    *var_s0 = &D_006B0C40;
    func_0041A3B0(var_s0);
    return;
}
