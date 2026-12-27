#include "common.h"

typedef struct {
    s32 a[8];
} S __attribute__((aligned(16)));

extern S D_00709590;
s32 sound_play(S *);
extern S D_0071F5C0;



/* Plays the alarm of the boost gauge, twice a second while the gauge is filled to more than 40 percent; at 100 percent
 * the robot overheats. */
void VehicleEntity_robot_playBoostAlarmSound(void) {
    S s = D_0071F5C0;
    sound_play(&s);
}
