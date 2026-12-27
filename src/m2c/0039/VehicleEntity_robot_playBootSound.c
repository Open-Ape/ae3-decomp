#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 q[2]; } M2CBlk2;
s32 sound_play();
void VehicleEntity_robot_playBoostSound();
extern M2CBlk2 D_0071F400;

/* Plays the sound of the starting robot and lets the sound of its jets begin. */
void VehicleEntity_robot_playBootSound(void *arg0) {
    sound_play(({ M2CBlk2 bv_t = *(M2CBlk2 *)(&D_0071F400); bv_t; }));
    VehicleEntity_robot_playBoostSound(arg0);
}
