#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                  /* extern */
M2C_UNK func_0010CE28();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
struct Entry *func_0047EB04(s32);                      /* static */
extern M2C_UNK *D_006A3280;
extern M2C_UNK D_006A5038;

void func_00480020(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5038;
    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK ***, 0x210) = &D_006A3280;
    func_0010CE28((u8 *)arg0 + 0x130);
    func_00103CE8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
