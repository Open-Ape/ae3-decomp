#include "common.h"

typedef struct {
    s32 a[8];
} S __attribute__((aligned(16)));

extern S D_00709590;
s32 sound_play(S *);
extern S D_0071F4E0;



/* Plays the sound for the end of a jump or of the first fall after the robot appeared. */
void VehicleEntity_robot_playLanding01Sound(void) {
    S s = D_0071F4E0;
    sound_play(&s);
}
