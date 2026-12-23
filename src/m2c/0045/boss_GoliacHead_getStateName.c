#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00271764())(M2C_UNK);
extern M2C_UNK (*Entity_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_Drag_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_Goliac_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_GoliacHead_vtable)(M2C_UNK **);
extern M2C_UNK D_006A3EE0;
extern M2C_UNK (*boss_Cannon_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_Weak_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_FTDEMO_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_StartDemo_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_Goliac2_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_CameraCtrl_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_FlyingTatol_vtable)(M2C_UNK **);
extern M2C_UNK (*boss_StreamManagerGA2_vtable)(M2C_UNK **);

s32 boss_GoliacHead_getStateName(s32 arg0, s32 arg1) {
    if (arg1 >= 7) {
        goto block_2;
    }
    return ((s32 *)&D_006A3EE0)[arg1];
block_2:
    return 0;
}
