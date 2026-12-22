#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001CA9E4();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006AEDB0;
extern M2C_UNK D_006AF010;

void func_005052A4(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006AEDB0;
    func_001CA9E4((u8 *)arg0 + 0xC);
    *var_s0 = &D_006AF010;
    func_0041A3B0(var_s0);
    return;
}
