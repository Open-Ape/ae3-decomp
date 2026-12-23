#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base();
M2C_UNK func_0023F9A0();
M2C_UNK func_0041A3B0();
extern M2C_UNK boss_bossBase_006A54E8_vtable;

void boss_bossBase_006A54E8_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &boss_bossBase_006A54E8_vtable;
    func_0023F9A0((u8 *)arg0 + 0x198);
    boss_bossBase_destruct_base(var_s0);
    func_0041A3B0(var_s0);
    return;
}
