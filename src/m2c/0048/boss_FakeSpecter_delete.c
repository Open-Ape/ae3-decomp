#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base();
M2C_UNK func_0010CE28();
M2C_UNK func_0010D608();
M2C_UNK Entity_kill();
M2C_UNK func_0041A3B0();
struct Entry *func_0047EB04(s32);
extern M2C_UNK boss_FakeSpecter_vtable;

void boss_FakeSpecter_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &boss_FakeSpecter_vtable;
    var_s0 = arg0;
    Entity_kill(arg0);
    func_0010D608((u8 *)var_s0 + 0x6C0);
    func_0010D608((u8 *)var_s0 + 0x640);
    func_0010D608((u8 *)var_s0 + 0x5C0);
    func_0010D608((u8 *)var_s0 + 0x540);
    func_0010D608((u8 *)var_s0 + 0x4C0);
    func_0010CE28((u8 *)var_s0 + 0x3E0);
    func_0010CE28((u8 *)var_s0 + 0x300);
    func_0010CE28((u8 *)var_s0 + 0x220);
    func_0010CE28((u8 *)var_s0 + 0x140);
    boss_bossBase_destruct_base(var_s0);
    func_0041A3B0(var_s0);
    return;
}
