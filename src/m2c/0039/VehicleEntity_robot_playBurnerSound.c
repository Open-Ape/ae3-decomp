#include "common.h"

typedef struct {
    s32 a[8];
} S __attribute__((aligned(16)));

extern S D_00709590;
s32 sound_play(S *);
extern S D_0071F520;



/* Plays the sound of the jets firing for a jump. */
void VehicleEntity_robot_playBurnerSound(void) {
    S s = D_0071F520;
    sound_play(&s);
}
