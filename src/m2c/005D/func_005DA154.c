#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0037D6B8();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK *D_006A2E98;
extern M2C_UNK D_006A8A68;
extern M2C_UNK *D_006B4FA0;

void func_005DA154(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B4FA0;
    func_0037D6B8((u8 *)arg0 + 0x348);
    M2C_FIELD(var_s0, M2C_UNK **, 0x58) = &D_006A8A68;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
