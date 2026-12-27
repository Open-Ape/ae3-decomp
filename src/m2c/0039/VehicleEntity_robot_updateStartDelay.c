#include "common.h"
#include "m2c_macros.h"
#include "game/vehicles/VehicleEntity_robot.h"

extern f32 game_pictureTime;
void VehicleEntity_robot_setState(void *, s32);

/* Counts down the half second after the player got in or out; after getting in, the robot can then be driven. */
void VehicleEntity_robot_updateStartDelay(VehicleEntity_robot *self)
{
    switch (self->unknown_968) {
    case 1:
        if (self->delay > 0.0f) {
            self->delay -= game_pictureTime;
            if (self->delay < 0.0f) {
                self->delay = 0.0f;
                M2C_FIELD(self->model, _Bool *, 0x11D) = 0;
            }
        }
        break;
    case 2:
        if (self->delay > 0.0f) {
            self->delay -= game_pictureTime;
            if (self->delay < 0.0f) {
                VehicleEntity_robot_setState(self, 3);
                self->delay = 0.0f;
                M2C_FIELD(self->model, _Bool *, 0x11D) = 0;
            }
        }
        break;
    /* matching device: keep the idle state explicit in the switch. */
    case 3:
        break;
    }
}
