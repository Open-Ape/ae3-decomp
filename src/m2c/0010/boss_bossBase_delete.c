#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();
M2C_UNK func_0010DB08();
M2C_UNK func_0010DEAC();
M2C_UNK func_0041A3B0();
extern M2C_UNK boss_bossBase_vtable;
extern M2C_UNK Entity_vtable;

void boss_bossBase_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &boss_bossBase_vtable;
    var_s0 = arg0;
    func_00103DD8(arg0);
    func_0010DB08(var_s0);
    func_0010DEAC((u8 *)var_s0 + 0x94);
    *var_s0 = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
