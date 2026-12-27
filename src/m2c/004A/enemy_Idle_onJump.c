#include "common.h"
#include "m2c_macros.h"

M2C_UNK GroundBehavior_prepareIdleJump(s32);

/* When the ambush gets the jump event, lets the ground behavior jump forward out of its hiding place. */
s32 enemy_Idle_onJump(void *arg0) {
    GroundBehavior_prepareIdleJump(M2C_FIELD(arg0, s32 *, 4));
    return 0;
}
