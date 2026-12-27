#include "quadword_pair.h"

s32 sound_play(const QuadwordPair *name);
void vehicleMarker_hideForFrames(s32 value);

extern QuadwordPair D_0071FE30;
extern QuadwordPair D_0071FE50;
extern QuadwordPair D_0071FE70;
extern QuadwordPair D_0071FE90;
extern QuadwordPair D_0071FEB0;

/* Plays the two sounds that are heard when the player gets into a vehicle. */
void vehicle_playBoardingSounds(void)
{
    QuadwordPair name = D_0071FE30;
    sound_play(&name);
    name = D_0071FE50;
    sound_play(&name);
}

/* Plays the three sounds of getting out of a vehicle and hides the marker over the vehicles for 60 frames. */
void vehicle_playLeavingSounds(void)
{
    QuadwordPair name = D_0071FE70;
    sound_play(&name);
    name = D_0071FE90;
    sound_play(&name);
    name = D_0071FEB0;
    sound_play(&name);
    vehicleMarker_hideForFrames(0x3C);
}
