#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018B7F8();
M2C_UNK func_0041A3B0();
extern M2C_UNK Entity_vtable;
extern M2C_UNK EnemyEntity_test_vtable;

void EnemyEntity_test_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &EnemyEntity_test_vtable;
    func_0018B7F8((u8 *)arg0 + 0x58);
    *var_s0 = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
