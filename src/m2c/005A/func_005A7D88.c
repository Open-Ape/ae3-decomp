#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003214CC();                      /* extern */
M2C_UNK func_0033D0E0();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B34F8;
extern M2C_UNK D_006B3520;
extern M2C_UNK (*D_006B3D98)(M2C_UNK **, M2C_UNK);

void func_005A7D88(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B34F8;
    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0x40) = &D_006B3520;
    func_003214CC((u8 *)arg0 + 0x40);
    func_0033D0E0(var_s0);
    func_0041A3B0(var_s0);
    return;
}
