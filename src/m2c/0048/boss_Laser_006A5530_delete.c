#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base();
M2C_UNK func_0041A3B0();
extern M2C_UNK boss_Laser_006A5530_vtable;

void boss_Laser_006A5530_delete(M2C_UNK **arg0) {
    *arg0 = &boss_Laser_006A5530_vtable;
    boss_bossBase_destruct_base(arg0);
    func_0041A3B0(arg0);
}
