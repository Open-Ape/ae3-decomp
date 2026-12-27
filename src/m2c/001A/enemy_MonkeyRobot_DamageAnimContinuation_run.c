#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_srb_nrm_Machine_dispatch(void *, M2C_UNK);
M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);
M2C_UNK hit_level_Machine_dispatch(void *, M2C_UNK);

/* After the damage animation, cancels movement, requests impulse if the robot only flinched or anger if it was knocked
 * down, and resets the hit reaction. */
void enemy_MonkeyRobot_DamageAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    void *temp_s1;

    M2C_FIELD(arg2, s32 *, 0x4B8) = 0;
    temp_s1 = arg2 + 0x72C;
    enemy_ActionMachine_dispatch(arg2 + 0x4C4, 1);
    zak_srb_nrm_Machine_dispatch(arg2, ((M2C_FIELD(*M2C_FIELD(temp_s1, void ***, 4), s32 (**)(s32), 8)(M2C_FIELD(arg2, s32 *, 0x730)) ^ 2) == 0) ? 7 : 1);
    hit_level_Machine_dispatch(temp_s1, 2);
}
