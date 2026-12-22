#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                  /* extern */
M2C_UNK func_0010CE28();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
struct Entry *func_0047EB04(s32);                      /* static */
extern M2C_UNK D_006A4C08;

void func_00475944(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006A4C08;
    func_0010CE28((u8 *)arg0 + 0x320);
    func_0010CE28((u8 *)var_s0 + 0x240);
    func_0010CE28((u8 *)var_s0 + 0x160);
    func_00103CE8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
