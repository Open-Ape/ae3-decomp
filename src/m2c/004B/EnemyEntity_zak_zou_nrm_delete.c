#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018A634();
M2C_UNK func_001B3728();
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
M2C_UNK func_0041A3B0();
M2C_UNK func_004B398C();
extern M2C_UNK Entity_vtable;
extern M2C_UNK EnemyEntity_zak_zou_nrm_vtable;

void EnemyEntity_zak_zou_nrm_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &EnemyEntity_zak_zou_nrm_vtable;
    var_s0 = arg0;
    func_0018A634();
    func_001B3728((u8 *)var_s0 + 0xB0);
    func_004B398C((u8 *)var_s0 + 0x64);
    *var_s0 = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
