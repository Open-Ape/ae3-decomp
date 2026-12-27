#include "common.h"

void PlayerEffects_scaleEffects(void *);
s32 SHandle_isAlive(s32);
s32 SHandle_h2p(s32);
void SoundEffect_keepAlive(char *);
extern s32 D_00697640[];

/* Before each picture, scales the effects at the player with the body and keeps the two lasting sounds alive, probably
 * so that they do not run out. */
void PlayerEffects_preDraw(void *self)
{
    s32 i;
    PlayerEffects_scaleEffects(self);
    for (i = 0; i < 2; i++) {
        s32 *slot = &D_00697640[i];
        if (SHandle_isAlive(*slot) & 0xFF)
            SoundEffect_keepAlive((char *)SHandle_h2p(*slot));
    }
}
