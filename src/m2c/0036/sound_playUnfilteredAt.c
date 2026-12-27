#include "common.h"

typedef struct {
    u128 a, b;
} Name;

s32 SoundEffectManager_playAt(s32, Name *, u128, s32, s32, s32, f32);

extern s32 D_00697D4C;

/* Plays a sound or stream at a place in the world, even if the same one has just been played; scripts use it for
 * streams, whose names begin with st_. */
s32 sound_playUnfilteredAt(const void *name, u128 a, s32 b, f32 t)
{
    Name copy = *(const Name *)name;
    return SoundEffectManager_playAt(D_00697D4C, &copy, a, b, 0, 0, t);
}
