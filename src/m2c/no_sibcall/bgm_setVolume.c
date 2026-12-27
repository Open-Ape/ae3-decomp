#include "common.h"

s32 SHandle_isAlive(void *);
void *SHandle_h2p(void *);
void BgmTask_setVolume(void *, f32);

/* Sets the volume of a piece of background music, 0.0 to 1.0; the fades of the music use it each picture. */
void bgm_setVolume(void *self, f32 value)
{
    if ((u8)SHandle_isAlive(self)) {
        BgmTask_setVolume(SHandle_h2p(self), value);
    }
}
