#include "common.h"
#include "m2c_macros.h"

void effects_playFocusLines(void);
void cameras_shake(f32, f32, f32, f32);
void VehicleEntity_robot_playMotion(void *, s32);
void VehicleEntity_robot_playPunchBlowSound(void *);

/* Called when a motion of the robot ends: after the first part of a punch it starts the blow, with lines, camera shake
 * and sound. */
void RobotPuppetListener_onMotionEnd(void *arg0, void *arg1) {
    s32 var_a1_2;
    s32 temp_t7;

    temp_t7 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x968);
    switch (temp_t7) {
    case 1:
        VehicleEntity_robot_playMotion(M2C_FIELD(arg0, void **, 4), 0);
        M2C_FIELD(arg1, s8 *, 0xF0) = 0;
        /* fallthrough */
    default:
        return;
    case 4:
        VehicleEntity_robot_playMotion(M2C_FIELD(arg0, void **, 4), 10);
        M2C_FIELD(arg1, s8 *, 0xF0) = 1;
        break;
    case 7:
        VehicleEntity_robot_playMotion(M2C_FIELD(arg0, void **, 4), 15);
        M2C_FIELD(arg1, s8 *, 0xF0) = 1;
        break;
    case 5:
    case 8:
        var_a1_2 = 0xE;
        VehicleEntity_robot_playMotion(M2C_FIELD(arg0, void **, 4), var_a1_2);
        M2C_FIELD(arg1, s8 *, 0xF0) = 0;
        effects_playFocusLines();
        cameras_shake(0.4f, 3.0f, 0.6f, 0.0f);
        VehicleEntity_robot_playPunchBlowSound(M2C_FIELD(arg0, void **, 4));
        return;
    case 6:
    case 9:
        var_a1_2 = 0xC;
        VehicleEntity_robot_playMotion(M2C_FIELD(arg0, void **, 4), var_a1_2);
        M2C_FIELD(arg1, s8 *, 0xF0) = 0;
        effects_playFocusLines();
        cameras_shake(0.4f, 3.0f, 0.6f, 0.0f);
        VehicleEntity_robot_playPunchBlowSound(M2C_FIELD(arg0, void **, 4));
        return;
    }
}
