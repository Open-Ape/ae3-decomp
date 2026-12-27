#include "common.h"
#include "m2c_macros.h"

M2C_UNK SoundEffectManager_removeResource();
extern void **D_00697D4C;
extern M2C_UNK D_00714268;
extern M2C_UNK D_00714278;
extern M2C_UNK D_00714288;
extern M2C_UNK D_00714290;
extern M2C_UNK D_007142A0;
extern M2C_UNK D_007142B0;

/* Gives back the sound effects that were in memory for the whole game, when the sound system ends. */
void sound_unloadResidentBanks(void) {
    SoundEffectManager_removeResource(D_00697D4C, &D_00714268);
    SoundEffectManager_removeResource(D_00697D4C, &D_00714278);
    SoundEffectManager_removeResource(D_00697D4C, &D_00714288);
    SoundEffectManager_removeResource(D_00697D4C, &D_00714290);
    SoundEffectManager_removeResource(D_00697D4C, &D_007142A0);
    SoundEffectManager_removeResource(D_00697D4C, &D_007142B0);
}
