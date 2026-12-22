#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00165220();                      /* extern */
M2C_UNK func_0033A1D0();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B30F0;
extern M2C_UNK (*D_006B3D98)(M2C_UNK **, M2C_UNK);

void func_0059FAD0(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B30F0;
    func_00165220((u8 *)arg0 + 0x404);
    func_0033A1D0((u8 *)var_s0 + 0x90);
    *var_s0 = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
