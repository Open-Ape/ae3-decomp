#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                  /* extern */
M2C_UNK func_0010CE28();                      /* extern */
M2C_UNK func_0010D608();                     /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A5320;

void func_00485D14(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006A5320;
    func_0010D608((u8 *)arg0 + 0x420);
    func_0010CE28((u8 *)var_s0 + 0x340);
    func_0010CE28((u8 *)var_s0 + 0x260);
    func_00103CE8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
