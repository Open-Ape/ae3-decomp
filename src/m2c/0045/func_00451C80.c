#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B3B8();                      /* extern */
M2C_UNK func_0041A3B0();                     /* extern */
extern s128 D_006A3638;
extern s128 D_006A3B18;

void func_00451C80(s128 **arg0) {
    s128 **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006A3B18;
    func_0020B3B8((u8 *)arg0 + 8);
    *var_s0 = &D_006A3638;
    func_0041A3B0(var_s0);
    return;
}
