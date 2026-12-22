#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003214CC();                      /* extern */
M2C_UNK func_0033D0E0();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B3548;
extern M2C_UNK D_006B3618;
extern M2C_UNK (*D_006B3D98)(M2C_UNK **, M2C_UNK);

void func_005A7CF4(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3548;
    var_s0 = arg0;
#ifndef VERSION_SCPS_15096
    M2C_FIELD(arg0, M2C_UNK **, 0x4C) = &D_006B3618;
    func_003214CC((u8 *)arg0 + 0x4C);
#endif
    func_0033D0E0(var_s0);
    func_0041A3B0(var_s0);
    return;
}
