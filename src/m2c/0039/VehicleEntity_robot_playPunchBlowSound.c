#include "common.h"

typedef struct {
    s32 a[8];
} S __attribute__((aligned(16)));

extern S D_00709590;
s32 sound_play(S *);
extern S D_0071F460;



/* Plays the sound for the blow of a punch and for the boosted attack. */
void VehicleEntity_robot_playPunchBlowSound(void) {
    S s = D_0071F460;
    sound_play(&s);
}
