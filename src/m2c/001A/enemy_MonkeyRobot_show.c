#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_show(s32, s32);
void enemy_MonkeyRobotMagazine_show(void *arg0, s32 arg1);

/* Changes visibility for the robot puppet and both magazine models together. */
void enemy_MonkeyRobot_show(void *arg0, s32 arg1) {
    s32 temp_s1;

    temp_s1 = arg1 & 0xFF;
    Puppet_show(M2C_FIELD(arg0, s32 *, 0x38), temp_s1);
    enemy_MonkeyRobotMagazine_show(arg0 + 0x18E0, temp_s1);
    enemy_MonkeyRobotMagazine_show(arg0 + 0x1990, temp_s1);
}
