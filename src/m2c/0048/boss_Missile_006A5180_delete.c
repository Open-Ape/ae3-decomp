#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base();
M2C_UNK func_0010CE28();
M2C_UNK func_0010D608();
M2C_UNK Entity_kill();
M2C_UNK func_0041A3B0();
struct Entry *func_0047EB04(s32);
extern M2C_UNK boss_Missile_006A5180_vtable;

void boss_Missile_006A5180_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &boss_Missile_006A5180_vtable;
    var_s0 = arg0;
    Entity_kill(arg0);
    func_0010D608((u8 *)var_s0 + 0x440);
    func_0010D608((u8 *)var_s0 + 0x3C0);
    func_0010D608((u8 *)var_s0 + 0x340);
    func_0010CE28((u8 *)var_s0 + 0x260);
    boss_bossBase_destruct_base(var_s0);
    func_0041A3B0(var_s0);
    return;
}
