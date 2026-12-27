#include "common.h"

extern "C" {
extern s32 D_00697640[];
s32 SHandle_isAlive(s32);
void sound_setPosition(s32, u128, s32, s32, f32);
}

/* Moves one of the player's two lasting sounds to another place in the stage. */
extern "C" void PlayerEffects_moveLoop(void *self, u128 name, s32 i)
{
    s32 *slot = &D_00697640[i];

    if (SHandle_isAlive(*slot) & 0xFF)
        sound_setPosition(*slot, name, 0x40, 0x40, 1.0f);
}
