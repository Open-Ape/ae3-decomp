#include "common.h"

s32 SHandle_isAlive(void *);
void *SHandle_h2p(void *);
void SoundEffect_setPosition(void *, u128);

/* Moves a running sound effect to another place in the world; called each picture for things that move while they sound. */
void sound_setPosition(void *self, u128 value)
{
    if ((u8)SHandle_isAlive(self)) {
        SoundEffect_setPosition(SHandle_h2p(self), value);
    }
}
