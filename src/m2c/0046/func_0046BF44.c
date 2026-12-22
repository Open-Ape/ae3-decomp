#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                  /* extern */
M2C_UNK func_0010CE28();                  /* extern */
M2C_UNK func_0020AF68();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A48B8;

void func_0046BF44(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006A48B8;
    var_s0 = arg0;
    func_0020AF68(arg0);
    func_0010CE28((u8 *)var_s0 + 0x870);
    func_0010CE28((u8 *)var_s0 + 0x790);
    func_0010CE28((u8 *)var_s0 + 0x6B0);
    func_0010CE28((u8 *)var_s0 + 0x5D0);
    func_00103CE8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
