#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_shi_Machine_dispatch(void *, M2C_UNK);

/* Rewinds the robot's sequence and requests Idle, once, when the enemy has been constructed and connected to its state
 * machine. */
s32 ShieldRobot_start(void **arg0, void *arg1) {
    M2C_FIELD(*arg0, M2C_UNK (**)(void **), 0xC0)(arg0);
    zak_shi_Machine_dispatch(arg1, 5);
    return 0;
}
