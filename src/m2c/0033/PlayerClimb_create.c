#include "common.h"
#include "m2c_macros.h"

void *(***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK **operator_new();
void PlayerClimb_construct(void *, void *);

/* Makes the state in which the player holds on to a bar and climbs on it. */
M2C_UNK **PlayerClimb_create(M2C_UNK **arg0) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;

    var_s1 = arg0;
    temp_v0 = operator_new(0x60);
    var_s0 = temp_v0;
    PlayerClimb_construct(temp_v0, var_s1);
    return var_s0;
}
