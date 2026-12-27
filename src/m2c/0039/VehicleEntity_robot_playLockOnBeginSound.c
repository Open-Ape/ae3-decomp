#include "common.h"

typedef struct {
    s32 a[8];
} S __attribute__((aligned(16)));

extern S D_00709590;
s32 sound_play(S *);
extern S D_0071F3C0;



/* Plays the sound that announces a lock when the target comes into the sight. */
void VehicleEntity_robot_playLockOnBeginSound(void) {
    S s = D_0071F3C0;
    sound_play(&s);
}
