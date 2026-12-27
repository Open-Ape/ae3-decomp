#include "common.h"
#include "m2c_macros.h"

s32 enemy_ActionMachine_dispatch(void *, M2C_UNK);
M2C_UNK enemy_MonkeyUfo_fireWeapon(void *, s32);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern M2C_UNK enemy_MonkeyUfo_ParalyzerAnimContinuation_vtable;
extern s128 D_00734CC0;
extern s8 D_00735088;
extern M2C_UNK *D_00735160;

/* After the paralyzer descent, requests animation, attempts to fire the selected weapon and stops vertical movement. */
void enemy_MonkeyUfo_ParalyzerDescentContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    void *var_s0;

    var_s0 = arg2;
    if (D_00735088 == 0) {
        D_00735088 = 1;
        D_00735160 = &enemy_MonkeyUfo_ParalyzerAnimContinuation_vtable;
    }
    M2C_FIELD(var_s0, s32 *, 0x5EC) = 0;
    M2C_FIELD(var_s0, s8 *, 0x5F0) = 0;
    M2C_FIELD(var_s0, s128 **, 0x5E4) = &D_00734CC0;
    M2C_FIELD(var_s0, s8 *, 0x5F2) = 0;
    M2C_FIELD(var_s0, M2C_UNK ***, 0x5FC) = &D_00735160;
    enemy_ActionMachine_dispatch(arg2 + 0x608, 3);
    enemy_MonkeyUfo_fireWeapon(var_s0 + 0x10, M2C_FIELD(var_s0, s32 *, 0x700));
    M2C_FIELD(var_s0, s32 *, 0x6FC) = 0;
}
