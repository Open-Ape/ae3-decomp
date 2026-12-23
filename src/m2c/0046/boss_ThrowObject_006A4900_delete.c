#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base();
M2C_UNK func_00103DD8();
M2C_UNK func_0010CE28();
M2C_UNK func_0010D608();
M2C_UNK func_0041A3B0();
extern M2C_UNK boss_ThrowObject_006A4900_vtable;

void boss_ThrowObject_006A4900_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &boss_ThrowObject_006A4900_vtable;
    var_s0 = arg0;
    func_00103DD8(arg0);
    func_0010D608((u8 *)var_s0 + 0x6E0);
    func_0010CE28((u8 *)var_s0 + 0x600);
    boss_bossBase_destruct_base(var_s0);
    func_0041A3B0(var_s0);
    return;
}
