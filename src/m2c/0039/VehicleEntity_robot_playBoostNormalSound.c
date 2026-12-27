#include "common.h"

typedef struct {
    s32 a[8];
} S __attribute__((aligned(16)));

extern S D_00709590;
s32 sound_play(S *);
extern S D_0071F5E0;



/* Plays the sound that tells the player that the robot has cooled down again. */
void VehicleEntity_robot_playBoostNormalSound(void) {
    S s = D_0071F5E0;
    sound_play(&s);
}
