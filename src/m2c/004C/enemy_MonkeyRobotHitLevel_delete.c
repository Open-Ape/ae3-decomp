#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK hit_level_Process_vtable;

/* Destroys the robot hit level process and releases its storage. */
void enemy_MonkeyRobotHitLevel_delete(M2C_UNK **arg0) {
    *arg0 = &hit_level_Process_vtable;
    operator_delete(arg0);
}
