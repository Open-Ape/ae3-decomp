#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base();
M2C_UNK func_0010D608();
M2C_UNK func_0041A3B0();
struct Entry *func_0047EB04(s32);
extern M2C_UNK *D_006A3280;
extern M2C_UNK boss_Floar_vtable;

void boss_Floar_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &boss_Floar_vtable;
    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK ***, 0x230) = &D_006A3280;
    func_0010D608((u8 *)arg0 + 0x1B0);
    func_0010D608((u8 *)var_s0 + 0x130);
    boss_bossBase_destruct_base(var_s0);
    func_0041A3B0(var_s0);
    return;
}
