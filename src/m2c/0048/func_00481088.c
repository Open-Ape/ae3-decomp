#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                  /* extern */
M2C_UNK func_0010CE28();                  /* extern */
M2C_UNK func_0010D608();                  /* extern */
M2C_UNK func_0020AF68();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
struct Entry *func_0047EB04(s32);                      /* static */
extern M2C_UNK D_006A5180;

void func_00481088(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006A5180;
    var_s0 = arg0;
    func_0020AF68(arg0);
    func_0010D608((u8 *)var_s0 + 0x440);
    func_0010D608((u8 *)var_s0 + 0x3C0);
    func_0010D608((u8 *)var_s0 + 0x340);
    func_0010CE28((u8 *)var_s0 + 0x260);
    func_00103CE8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
