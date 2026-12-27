#include "common.h"

typedef struct {
    s32 a[8];
} S __attribute__((aligned(16)));

extern S D_00709590;
s32 sound_play(S *);
extern S D_0071F3E0;



/* Plays the sound for a target that is now locked. */
void VehicleEntity_robot_playLockOnSound(void) {
    S s = D_0071F3E0;
    sound_play(&s);
}
