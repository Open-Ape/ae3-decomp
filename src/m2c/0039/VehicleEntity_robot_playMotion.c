#include "common.h"
#include "m2c_macros.h"
#include "game/vehicles/VehicleEntity_robot.h"

M2C_UNK Puppet_applyMotions();
s32 Puppet_setMotion(s32, void *, s32, s32, f32);
f32 Puppet_getMotionLength();
extern u8 D_00699E10[][32];

/* Starts one of the 19 motions of the robot by its number in the list. */
void VehicleEntity_robot_playMotion(VehicleEntity_robot *self, s32 arg1) {
    s32 var_s0;

    var_s0 = (s32)self->model;
    if (Puppet_setMotion(var_s0, D_00699E10[arg1], 0, 0, 0.0f) != 0) {
        Puppet_applyMotions(var_s0);
    }
    Puppet_getMotionLength(var_s0, 0, 0);
}
