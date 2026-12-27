#include "common.h"

extern s32 D_00697D4C;
extern s32 D_00697F3C;
extern s32 D_00697F44;
extern s32 D_00697F5C;
extern s32 D_00697F64;
extern s32 D_00697F6C;
extern s32 playerStatus;
extern char D_00714268[];
extern char D_00714278[];
extern char D_00714288[];
extern char D_00714290[];
extern char D_007142A0[];
extern char D_007142B0[];

s32 SoundEffectManager_addResource(s32, char *, s32, s32, s32, s32);
s32 playerVoice_useBoy(void);
s32 playerVoice_useGirl(void);
s32 stageSounds_registerAll(void);
s32 areaSounds_registerAll(void);
s32 costumeVoices_registerAll(void);
s32 mgsSoundSlot_create(void);

/* Loads the sound effects that stay in memory for the whole game and prepares the lists of those that are loaded later. */
void sound_loadResidentBanks(void) {
    SoundEffectManager_addResource(D_00697D4C, D_00714268, D_00697F5C, 0, 0, 0);
    SoundEffectManager_addResource(D_00697D4C, D_00714278, D_00697F64, 0, 0, 0);
    SoundEffectManager_addResource(D_00697D4C, D_00714288, D_00697F6C, 0, 0, 0);
    SoundEffectManager_addResource(D_00697D4C, D_00714290, D_00697F44, 0, 0, 0);
    SoundEffectManager_addResource(D_00697D4C, D_007142A0, D_00697F44, 0, 0, 0);
    SoundEffectManager_addResource(D_00697D4C, D_007142B0, D_00697F3C, 0, 0, 0);
    if (playerStatus == 0) {
        playerVoice_useBoy();
    } else if (playerStatus == 1) {
        playerVoice_useGirl();
    }
    stageSounds_registerAll();
    areaSounds_registerAll();
    costumeVoices_registerAll();
    mgsSoundSlot_create();
}
