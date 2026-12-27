#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_shi_Machine_dispatch(void *, M2C_UNK);

/* Requests Idle as soon as the robot enters Test. */
s32 ShieldRobot_enterTest(s32 arg0, void *arg1) {
    zak_shi_Machine_dispatch(arg1, 5);
    return 0;
}
