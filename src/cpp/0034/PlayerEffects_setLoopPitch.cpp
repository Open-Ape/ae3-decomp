#include "common.h"

extern s32 D_00697640[];
extern "C" s32 SHandle_isAlive(s32);
extern "C" void sound_setPitch(s32, s32);

/* Changes the pitch of one of the player's two lasting sounds, 1 is normal; the radar gets faster near a monkey. */
extern "C" void PlayerEffects_setLoopPitch(void *, int index, f32 value)
{
    s32 *slot = (s32 *)((index << 2) + (s32)D_00697640);
    s32 volume = (s32)(value * 4096.0f);
    if (SHandle_isAlive(*slot) & 0xFF)
        sound_setPitch(*slot, volume);
}
