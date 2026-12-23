#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base(M2C_UNK (***)(M2C_UNK));
M2C_UNK func_0010B334();
M2C_UNK (***func_00271764())(M2C_UNK);
M2C_UNK func_0041A3B0(M2C_UNK (***)(M2C_UNK));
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

void boss_StreamManagerGA2_delete(M2C_UNK (***arg0)(M2C_UNK)) {
    M2C_UNK (***var_s0)(M2C_UNK);

    var_s0 = arg0;
    *var_s0 = &boss_StreamManagerGA2_vtable;
    func_0010B334((u8 *)arg0 + 300);
    boss_bossBase_destruct_base(var_s0);
    func_0041A3B0(var_s0);
    return;
}
