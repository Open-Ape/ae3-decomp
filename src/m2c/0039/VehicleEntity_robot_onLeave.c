#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZdlPv(s32);
M2C_UNK cameras_change(s32, M2C_UNK, f32);
s32 playerCamera_find();
M2C_UNK sound_stop(s32, M2C_UNK);
M2C_UNK RobotHud_destruct(s32);
M2C_UNK RobotJet_stop(void *);
M2C_UNK VehicleEntity_robot_setState(void *, M2C_UNK);
M2C_UNK vehicle_playLeavingSounds();
M2C_UNK vehicle_playRideSmoke(void *, s128);

/* Called when the player gets out: ends the display, the jets and the sound and changes back to the camera of the
 * player. */
void VehicleEntity_robot_onLeave(void *arg0) {
    s32 temp_s0;
    s32 temp_v0;
    s32 var_s0;
    void *temp_a0;

    M2C_FIELD(arg0, s8 *, 0x8D4) = 0;
    vehicle_playLeavingSounds();
    temp_v0 = playerCamera_find();
    if (temp_v0 != 0) {
        cameras_change(temp_v0, 0, 2.0f);
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0x998);
    if (temp_s0 != 0) {
        RobotHud_destruct(temp_s0);
        _ZdlPv(temp_s0);
    }
    M2C_FIELD(arg0, s32 *, 0x998) = 0;
    var_s0 = 0;
    VehicleEntity_robot_setState(arg0, 1);
    vehicle_playRideSmoke(arg0, M2C_FIELD(arg0, s128 *, 0x9B0));
    do {
        temp_a0 = arg0 + (var_s0 * 0x70);
        var_s0 += 1;
        RobotJet_stop(temp_a0 + 0xA60);
    } while (var_s0 < 7);
    sound_stop(M2C_FIELD(arg0, s32 *, 0xD70), 1);
}
