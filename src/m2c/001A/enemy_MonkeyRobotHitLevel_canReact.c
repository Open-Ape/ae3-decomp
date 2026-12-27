#include "common.h"
#include "m2c_macros.h"

/* Allows a hit reaction when the robot's reaction suppression flag is clear. */
s32 enemy_MonkeyRobotHitLevel_canReact(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0x7D2) ^ 1;
}
