#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B3B8();                      /* extern */
extern s32 D_006A2E98;
extern s32 D_006B3CE0;

void func_005B329C(s32 **arg0) {
    s32 **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B3CE0;
    func_0020B3B8((u8 *)arg0 + 0x58);
    *var_s0 = &D_006A2E98;
    return;
}
