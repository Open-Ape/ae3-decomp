#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                  /* extern */
M2C_UNK func_0010CE28();                  /* extern */
M2C_UNK func_0010D608();                  /* extern */
M2C_UNK func_0020AF68();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
struct Entry *func_0047EB04(s32);                      /* static */
extern M2C_UNK D_006A4FF0;

void func_004807A0(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006A4FF0;
    var_s0 = arg0;
    func_0020AF68(arg0);
    func_0010D608((u8 *)var_s0 + 0x6C0);
    func_0010D608((u8 *)var_s0 + 0x640);
    func_0010D608((u8 *)var_s0 + 0x5C0);
    func_0010D608((u8 *)var_s0 + 0x540);
    func_0010D608((u8 *)var_s0 + 0x4C0);
    func_0010CE28((u8 *)var_s0 + 0x3E0);
    func_0010CE28((u8 *)var_s0 + 0x300);
    func_0010CE28((u8 *)var_s0 + 0x220);
    func_0010CE28((u8 *)var_s0 + 0x140);
    func_00103CE8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
