#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001BC794();                      /* extern */
extern M2C_UNK D_006AEE20;
extern M2C_UNK D_006AF010;

void func_00504EC8(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006AEE20;
    func_001BC794((u8 *)arg0 + 0xC);
    *var_s0 = &D_006AF010;
    return;
}
