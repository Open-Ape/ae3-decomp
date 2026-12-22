#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018A634();                            /* extern */
M2C_UNK func_001AE984();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A7B38;

void func_004A8C84(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006A7B38;
    var_s0 = arg0;
    func_0018A634();
    func_001AE984((u8 *)var_s0 + 0x70);
    *var_s0 = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
