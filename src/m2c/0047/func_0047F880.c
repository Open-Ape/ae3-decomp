#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                  /* extern */
M2C_UNK func_0010CE28();                  /* extern */
M2C_UNK func_0020AF68();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
struct Entry *func_0047EB04(s32);                      /* static */
extern M2C_UNK D_006A50C8;

void func_0047F880(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006A50C8;
    var_s0 = arg0;
    func_0020AF68(arg0);
    func_0010CE28((u8 *)var_s0 + 0x460);
    func_0010CE28((u8 *)var_s0 + 0x380);
    func_0010CE28((u8 *)var_s0 + 0x2A0);
    func_0010CE28((u8 *)var_s0 + 0x1C0);
    func_00103CE8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
