#include "common.h"
#include "m2c_macros.h"

s32 (***DebugMenuItems_get(void *, s32))(M2C_UNK);
M2C_UNK enemy_ActionMachine_dispatch();
M2C_UNK Puppet_setOptions();
extern void **(***effects_host)(M2C_UNK);
extern M2C_UNK GroundContinuation_EndMotionAfterBearclaw_vtable;
extern M2C_UNK D_00732080;
extern s8 D_00732188;
extern M2C_UNK *D_007321E8;

/* After the jump, immediately applies the end options, cancels ordinary movement and starts Bearclaw with a completion
 * callback. */
void GroundContinuation_BearclawAfterJump_run(s32 arg0, s32 arg1, void *arg2) {
    s32 temp_t5;
    void *temp_s1;

    temp_t5 = arg2 + 0x340;
    temp_s1 = arg2 + 0x540;
    if (D_00732188 == 0) {
        D_00732188 = 1;
        D_007321E8 = &GroundContinuation_EndMotionAfterBearclaw_vtable;
    }
    M2C_FIELD(arg2, s32 *, 0x540) = temp_t5;
    M2C_FIELD(M2C_FIELD(arg2, void **, 0x340), M2C_UNK (**)(s32, void *), 0x34)(temp_t5, temp_s1);
    Puppet_setOptions(M2C_FIELD(M2C_FIELD(arg2, void **, 8), s32 *, 0x14), &D_00732080, 0, 1);
    M2C_FIELD(arg2, s32 *, 0x43C) = 0;
    enemy_ActionMachine_dispatch(arg2 + 0x4D4, 1);
    M2C_FIELD(arg2, s32 *, 0x344) = (s32) M2C_FIELD(M2C_FIELD(arg2, void **, 8), s32 *, 0x14);
    M2C_FIELD(arg2, M2C_UNK ***, 0x4AC) = &D_007321E8;
    enemy_ActionMachine_dispatch(temp_s1, 3);
}
