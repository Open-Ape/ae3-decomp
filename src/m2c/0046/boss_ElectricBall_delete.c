#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base();
M2C_UNK func_0010CE28();
M2C_UNK func_00165220();
M2C_UNK func_0041A3B0();
extern M2C_UNK boss_ElectricBall_vtable;

void boss_ElectricBall_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &boss_ElectricBall_vtable;
    func_00165220((u8 *)arg0 + 0x12C);
    func_0010CE28((u8 *)var_s0 + 0x550);
    boss_bossBase_destruct_base(var_s0);
    func_0041A3B0(var_s0);
    return;
}
