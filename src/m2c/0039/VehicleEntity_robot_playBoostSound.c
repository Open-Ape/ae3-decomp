#include "common.h"
#include "m2c_macros.h"
#include "game/vehicles/VehicleEntity_robot.h"

typedef struct { s128 q[2]; } M2CBlk2;
s32 sound_play();
M2C_UNK sound_stop();
extern M2CBlk2 D_0071F420;

/* Starts the sound of the jets anew when the robot starts or goes back to standing; it is stopped when the player gets
 * out. */
void VehicleEntity_robot_playBoostSound(VehicleEntity_robot *self) {
    sound_stop(self->unknown_D70, 1);
    self->unknown_D70 = sound_play(({ M2CBlk2 bv_t = *(M2CBlk2 *)(&D_0071F420); bv_t; }));
}
