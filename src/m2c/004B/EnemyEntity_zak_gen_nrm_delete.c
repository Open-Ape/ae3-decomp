#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018A634();
M2C_UNK func_0019496C();
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
M2C_UNK func_0041A3B0();
extern M2C_UNK Entity_vtable;
extern M2C_UNK EnemyEntity_zak_gen_nrm_vtable;

void EnemyEntity_zak_gen_nrm_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &EnemyEntity_zak_gen_nrm_vtable;
    var_s0 = arg0;
    func_0018A634();
    func_0019496C((u8 *)var_s0 + 0xA0);
    *var_s0 = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
