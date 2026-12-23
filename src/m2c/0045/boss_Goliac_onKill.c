#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103F8C(M2C_UNK (***)(M2C_UNK), s32);
M2C_UNK (***func_00271764())(M2C_UNK);
extern M2C_UNK (*Entity_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_Drag_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_Goliac_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_GoliacHead_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_Cannon_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_Weak_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_FTDEMO_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_StartDemo_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_Goliac2_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_CameraCtrl_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_FlyingTatol_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_StreamManagerGA2_vtable)(M2C_UNK **);

void boss_Goliac_onKill(M2C_UNK (***arg0)(M2C_UNK)) {
    M2C_UNK (***var_s0)(M2C_UNK);

    var_s0 = arg0;
    func_00103F8C(var_s0, M2C_FIELD(var_s0, s32 *, 0x124));
    func_00103F8C(var_s0, M2C_FIELD(var_s0, s32 *, 0x128));
    return;
}
