#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base(M2C_UNK (***)(M2C_UNK));
M2C_UNK func_0010D608(M2C_UNK (***)(M2C_UNK));
M2C_UNK func_0023F9A0(M2C_UNK (***)(M2C_UNK));
M2C_UNK (***func_00271764())(M2C_UNK);
M2C_UNK func_0041A3B0(M2C_UNK (***)(M2C_UNK));
extern M2C_UNK (*Entity_vtable)(M2C_UNK **);
extern M2C_UNK D_006A3280;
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

void boss_Cannon_delete(M2C_UNK (***arg0)(M2C_UNK)) {
    M2C_UNK (***var_s0)(M2C_UNK);

    M2C_FIELD(arg0, M2C_UNK (***)(M2C_UNK *), 0) = &boss_Cannon_vtable;
    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0x2F0) = &D_006A3280;
    func_0010D608((u8 *)arg0 + 0x270);
    func_0010D608((u8 *)var_s0 + 0x1F0);
    func_0010D608((u8 *)var_s0 + 0x170);
    func_0023F9A0((u8 *)var_s0 + 0x128);
    boss_bossBase_destruct_base(var_s0);
    func_0041A3B0(var_s0);
    return;
}
