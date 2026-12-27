#include "common.h"

typedef struct {
    s32 a[8];
} S __attribute__((aligned(16)));

extern S D_00709590;
s32 sound_play(S *);
extern S D_0071F440;



/* Plays the sound for the first part of a punch, when the arm is drawn back. */
void VehicleEntity_robot_playPunchBeginSound(void) {
    S s = D_0071F440;
    sound_play(&s);
}
