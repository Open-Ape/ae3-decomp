#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base();
M2C_UNK func_0010CE28();
M2C_UNK func_0041A3B0();
struct Entry *func_0047EB04(s32);
extern M2C_UNK boss_Explosion_vtable;

void boss_Explosion_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &boss_Explosion_vtable;
    func_0010CE28((u8 *)arg0 + 0x160);
    boss_bossBase_destruct_base(var_s0);
    func_0041A3B0(var_s0);
    return;
}
