#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base(M2C_UNK **);
M2C_UNK func_0041A3B0(M2C_UNK **);
extern M2C_UNK boss_CameraCtrl_vtable;

void boss_CameraCtrl_delete(M2C_UNK **arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &boss_CameraCtrl_vtable;
    func_0041A3B0(M2C_FIELD(arg0, M2C_UNK ***, 0x124));
    boss_bossBase_destruct_base(arg0);
    func_0041A3B0(arg0);
}
