#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_004EFC50();                      /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A8A68;
extern M2C_UNK D_006AE5F0;

void func_0022D018(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE5F0;
    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0xD4) = &D_006A8A68;
    func_004EFC50((u8 *)arg0 + 0x60);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
