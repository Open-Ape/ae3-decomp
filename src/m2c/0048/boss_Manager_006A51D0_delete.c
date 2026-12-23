#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_Manager_destruct_base();
M2C_UNK func_0041A3B0(M2C_UNK **);
extern M2C_UNK boss_Manager_006A51D0_vtable;

void boss_Manager_006A51D0_delete(M2C_UNK **arg0) {
    *arg0 = &boss_Manager_006A51D0_vtable;
    boss_Manager_destruct_base(arg0);
    func_0041A3B0(arg0);
}
