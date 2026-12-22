#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001C9D3C();                      /* extern */
extern M2C_UNK D_006AEF60;
extern M2C_UNK D_006AF010;

void func_00504478(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006AEF60;
    func_001C9D3C((u8 *)arg0 + 0xC);
    *var_s0 = &D_006AF010;
    return;
}
