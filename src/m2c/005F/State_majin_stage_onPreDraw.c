#include "common.h"
#include "m2c_macros.h"

M2C_UNK collision_addSphere(M2C_UNK, s128, f32, void *, M2C_UNK);
M2C_UNK EntityStateMachine_preDraw(s32);

void State_majin_stage_onPreDraw(void *arg0) {
    void *temp_a2;

    EntityStateMachine_preDraw(M2C_FIELD(arg0, s32 *, 0x40));
    temp_a2 = M2C_FIELD(arg0, void **, 0x14);
    collision_addSphere(1, M2C_FIELD(temp_a2, s128 *, 0x30), 60.0f, temp_a2, 0);
}
