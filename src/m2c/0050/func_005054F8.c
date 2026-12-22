#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001C6890();                      /* extern */
extern M2C_UNK D_006AED60;
extern M2C_UNK D_006AF010;

void func_005054F8(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006AED60;
    func_001C6890((u8 *)arg0 + 0xC);
    *var_s0 = &D_006AF010;
    return;
}
