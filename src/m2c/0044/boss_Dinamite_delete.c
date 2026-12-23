#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base();
M2C_UNK func_0010C83C();
M2C_UNK func_0010D608();
M2C_UNK func_0041A3B0();
extern M2C_UNK boss_Dinamite_vtable;
extern M2C_UNK D_006A34F0;

void boss_Dinamite_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &boss_Dinamite_vtable;
    func_0010D608((u8 *)arg0 + 0x270);
    M2C_FIELD(var_s0, M2C_UNK **, 0x218) = &D_006A34F0;
    func_0010C83C((u8 *)var_s0 + 0x218);
    boss_bossBase_destruct_base(var_s0);
    func_0041A3B0(var_s0);
    return;
}
