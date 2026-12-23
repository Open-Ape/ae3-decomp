#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base();
M2C_UNK func_0010CE28();
M2C_UNK func_0010D608();
M2C_UNK func_0041A3B0();
extern M2C_UNK boss_Missile_006A4358_vtable;

void boss_Missile_006A4358_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &boss_Missile_006A4358_vtable;
    func_0010D608((u8 *)arg0 + 0x390);
    func_0010D608((u8 *)var_s0 + 0x310);
    func_0010D608((u8 *)var_s0 + 0x290);
    func_0010CE28((u8 *)var_s0 + 0x1B0);
    boss_bossBase_destruct_base(var_s0);
    func_0041A3B0(var_s0);
    return;
}
