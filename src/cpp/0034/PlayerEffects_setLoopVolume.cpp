#include "common.h"

extern s32 D_00697640[];
extern "C" s32 SHandle_isAlive(s32);
extern "C" void sound_setVolume(s32, s32);

/* Changes the volume of one of the player's two lasting sounds, from 0 to 1. */
extern "C" void PlayerEffects_setLoopVolume(void *, int index, f32 value)
{
    s32 *slot = (s32 *)((index << 2) + (s32)D_00697640);
    s32 volume = (s32)(value * 127.0f);
    if (SHandle_isAlive(*slot) & 0xFF)
        sound_setVolume(*slot, volume);
}
