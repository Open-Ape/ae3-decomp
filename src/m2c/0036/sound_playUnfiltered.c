#include "quadword_pair.h"

extern void *D_00697D4C;
s32 SoundEffectManager_play(void *self, const QuadwordPair *key);

/* Plays a sound or stream without a place in the world, even if the same one has just been played; used by minigames
 * and scripts. */
s32 sound_playUnfiltered(const void *input)
{
    QuadwordPair key = *(const QuadwordPair *)input;
    return SoundEffectManager_play(D_00697D4C, &key);
}
