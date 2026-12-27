#include "common.h"

typedef struct {
    s32 a[8];
} S __attribute__((aligned(16)));

extern S D_00709590;
s32 sound_play(S *);
extern S D_0071F4C0;



/* Plays the sound for a punch that hits an object which takes the hit. */
void VehicleEntity_robot_playPunchHitBigSound(void) {
    S s = D_0071F4C0;
    sound_play(&s);
}
