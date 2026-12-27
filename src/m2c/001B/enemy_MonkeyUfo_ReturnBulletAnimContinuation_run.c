#include "common.h"
#include "m2c_macros.h"

s32 enemy_ActionMachine_dispatch(void *, M2C_UNK);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern M2C_UNK enemy_MonkeyUfo_ReturnBulletShotAnimContinuation_vtable;
extern s128 D_00734E00;
extern s8 D_007350B0;
extern M2C_UNK *D_007351A8;

/* When the hatch opens for a return bullet, the UFO starts the firing animation. */
void enemy_MonkeyUfo_ReturnBulletAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    if (D_007350B0 == 0) {
        D_007350B0 = 1;
        D_007351A8 = &enemy_MonkeyUfo_ReturnBulletShotAnimContinuation_vtable;
    }
    M2C_FIELD(arg2, s32 *, 0x5EC) = 0;
    M2C_FIELD(arg2, s8 *, 0x5F0) = 0;
    M2C_FIELD(arg2, s128 **, 0x5E4) = &D_00734E00;
    M2C_FIELD(arg2, s8 *, 0x5F2) = 0;
    M2C_FIELD(arg2, M2C_UNK ***, 0x5FC) = &D_007351A8;
    enemy_ActionMachine_dispatch(arg2 + 0x608, 3);
}
