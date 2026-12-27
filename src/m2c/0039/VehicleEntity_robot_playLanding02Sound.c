#include "common.h"

typedef struct {
    s32 a[8];
} S __attribute__((aligned(16)));

extern S D_00709590;
s32 sound_play(S *);
extern S D_0071F500;



/* Plays the sound of the feet when the robot jumps off or touches the ground again. */
void VehicleEntity_robot_playLanding02Sound(void) {
    S s = D_0071F500;
    sound_play(&s);
}
