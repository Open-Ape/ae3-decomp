#include "common.h"
#include "m2c_macros.h"

s32 (***DebugMenuItems_get(void *, s32))(M2C_UNK);
M2C_UNK Zenmai_preDraw();
M2C_UNK enemy_Drill_preDraw();
M2C_UNK enemy_Scope_preDraw();
M2C_UNK enemy_Punch_preDraw();
M2C_UNK enemy_Flame_preDraw();
M2C_UNK enemy_Propel_preDraw();
M2C_UNK Puppet_onLocalMatricesChanged();
extern void **(***effects_host)(M2C_UNK);

/* Prepares the windup key and other attached components before drawing the puppet and refreshes its local matrices
 * when required. */
void GroundBehavior_preDrawComponents(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 var_s1;
    s32 var_s1_2;
    void *temp_a0_3;

    var_s1 = 0;
    Zenmai_preDraw(M2C_FIELD(arg0, void **, 8) + 0x610);
    do {
        temp_a0 = M2C_FIELD(arg0, void **, 8) + (var_s1 * 0x1C);
        var_s1 += 1;
        enemy_Drill_preDraw(temp_a0 + 0x6E0);
    } while (var_s1 < 2);
    var_s1_2 = 0;
    enemy_Scope_preDraw(M2C_FIELD(arg0, void **, 8) + 0x720);
    enemy_Punch_preDraw(M2C_FIELD(arg0, void **, 8) + 0x780);
    do {
        temp_a0_2 = M2C_FIELD(arg0, void **, 8) + (var_s1_2 * 0x60);
        var_s1_2 += 1;
        enemy_Propel_preDraw(temp_a0_2 + 0x790);
    } while (var_s1_2 < 3);
    enemy_Flame_preDraw(M2C_FIELD(arg0, void **, 8) + 0x8B0);
    temp_a0_3 = M2C_FIELD(arg0, void **, 8);
    if (M2C_FIELD(temp_a0_3, s32 *, 0x8CC) == 0) {
        Puppet_onLocalMatricesChanged(M2C_FIELD(temp_a0_3, s32 *, 0x14));
    }
}
