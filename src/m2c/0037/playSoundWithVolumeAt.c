#include "common.h"

typedef struct {
    u128 a, b;
} Name;

s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);

/* Plays a sound at a point of the stage, with a factor for its volume; the breath objects pass 3. */
void playSoundWithVolumeAt(Name *name, s128 pos, f32 volume)
{
    Name copy = *name;
    sound_playAt(&copy, pos, 0x40, 0x40, 0, 0, 0, volume);
}
