#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_Manager_destruct_base();
M2C_UNK func_0041A3B0();
void func_004623A0();
extern M2C_UNK boss_Manager_006A44A8_vtable;

void boss_Manager_006A44A8_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &boss_Manager_006A44A8_vtable;
    func_004623A0((u8 *)arg0 + 0x68);
    boss_Manager_destruct_base(var_s0);
    func_0041A3B0(var_s0);
    return;
}
