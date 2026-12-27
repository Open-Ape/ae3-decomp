#include "common.h"

typedef struct {
    s32 a[8];
} S __attribute__((aligned(16)));

extern S D_00709590;
s32 sound_play(S *);
extern S D_0071F4A0;



/* Plays the sound for a punch that hits something without harming it, probably because the object answers that it is
 * protected. */
void VehicleEntity_robot_playPunchHitSmall02Sound(void) {
    S s = D_0071F4A0;
    sound_play(&s);
}
