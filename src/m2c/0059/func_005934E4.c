#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00352A6C();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B28B8;

void func_005934E4(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B28B8;
    func_00352A6C((u8 *)arg0 + 0x340);
    func_0058DE6C((u8 *)var_s0 + 0x330);
    *var_s0 = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
