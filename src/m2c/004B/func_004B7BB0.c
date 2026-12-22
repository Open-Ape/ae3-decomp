#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B3B8();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A85F8;

void func_004B7BB0(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006A85F8;
    func_0020B3B8((u8 *)arg0 + 4);
    func_0041A3B0(var_s0);
    return;
}
