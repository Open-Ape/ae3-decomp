#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001D344C();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006AEF90;
extern M2C_UNK D_006AF010;

void func_0050432C(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006AEF90;
    func_001D344C((u8 *)arg0 + 0xC);
    *var_s0 = &D_006AF010;
    func_0041A3B0(var_s0);
    return;
}
