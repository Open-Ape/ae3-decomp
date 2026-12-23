#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base();
M2C_UNK func_0010CE28();
M2C_UNK Entity_kill();
M2C_UNK func_0041A3B0();
extern M2C_UNK boss_Laser_006A48B8_vtable;

void boss_Laser_006A48B8_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &boss_Laser_006A48B8_vtable;
    var_s0 = arg0;
    Entity_kill(arg0);
    func_0010CE28((u8 *)var_s0 + 0x870);
    func_0010CE28((u8 *)var_s0 + 0x790);
    func_0010CE28((u8 *)var_s0 + 0x6B0);
    func_0010CE28((u8 *)var_s0 + 0x5D0);
    boss_bossBase_destruct_base(var_s0);
    func_0041A3B0(var_s0);
    return;
}
