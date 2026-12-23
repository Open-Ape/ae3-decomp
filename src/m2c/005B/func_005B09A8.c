#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
M2C_UNK func_0041A3B0();
extern s32 D_006B3BA8;

void func_005B09A8(s32 **arg0) {
    s32 **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B3BA8;
    EntityHandle_destruct((u8 *)arg0 + 0x60);
    func_0041A3B0(var_s0);
    return;
}
