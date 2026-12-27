#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbBgmDesc_destruct();
void CTask_kill();
M2C_UNK SoundEffectManager_destruct();
M2C_UNK sound_unloadResidentBanks();
M2C_UNK SoundBgm_shutDown();
M2C_UNK SoundBgm_endCostumeLoad();
M2C_UNK bgm_clearAreaMusicName();
M2C_UNK playerVoice_reset();
M2C_UNK costumeBgm_forgetName();
M2C_UNK loadedMusicBanks_destroy();
M2C_UNK stageSounds_unload();
M2C_UNK soundFilter_finish();
M2C_UNK SoundConfig_destruct();
M2C_UNK genieSongs_create();
M2C_UNK genieSongs_delete();
M2C_UNK SpuCache_destruct();
M2C_UNK SoundBdLoader_destruct();
M2C_UNK MemoryManager_free();
M2C_UNK **SHandle_h2p();
s32 SHandle_isAlive();
M2C_UNK operator_delete();
M2C_UNK vector_destruct_base_String();
M2C_UNK vector_destroyPointers_String();
extern M2C_UNK **D_00697D4C;
extern M2C_UNK **D_00697F10;
extern void *D_00697F2C;
extern void *D_00697F30;
extern M2C_UNK **D_006981A8;
extern M2C_UNK **D_006981D0;
extern M2C_UNK **D_006981D8;

/* Takes the sound system down when the static data of the game is unloaded: deletes its parts, tables, buffers and
 * banks. */
void Sound_shutDown(void) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    M2C_UNK **temp_s0_3;
    M2C_UNK **temp_s0_4;
    M2C_UNK **temp_s0_5;
    M2C_UNK **temp_s1;

    temp_s0 = D_006981D0;
    if (temp_s0 != NULL) {
        SpuCache_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    D_006981D0 = NULL;
    temp_s0_2 = D_006981D8;
    if (temp_s0_2 != NULL) {
        SoundBdLoader_destruct(temp_s0_2);
        operator_delete(temp_s0_2);
    }
    D_006981D8 = NULL;
    temp_s0_3 = D_006981A8;
    if (temp_s0_3 != NULL) {
        SoundConfig_destruct(temp_s0_3);
        operator_delete(temp_s0_3);
    }
    D_006981A8 = NULL;
    if (SHandle_isAlive(M2C_FIELD(D_00697F10, s32 *, 0xC)) & 0xFF) {
        CTask_kill(SHandle_h2p(M2C_FIELD(D_00697F10, s32 *, 0xC)));
    }
    temp_s1 = D_00697F10;
    if (temp_s1 != NULL) {
        temp_s0_4 = M2C_FIELD(temp_s1, M2C_UNK ***, 0x18);
        if (temp_s0_4 != NULL) {
            ExdbBgmDesc_destruct(temp_s0_4);
            operator_delete(temp_s0_4);
            M2C_FIELD(temp_s1, s32 *, 0x18) = 0;
        }
        {s32 e = M2C_FIELD(temp_s1, s32 *, 0); vector_destroyPointers_String(e, M2C_FIELD(temp_s1, s32 *, 4), 0);}
        vector_destruct_base_String(temp_s1);
        operator_delete(temp_s1);
    }
    D_00697F10 = NULL;
    if (D_00697F30 != NULL) {
        MemoryManager_free(D_00697F30);
        D_00697F30 = NULL;
    }
    if (D_00697F2C != NULL) {
        MemoryManager_free(D_00697F2C);
        D_00697F2C = NULL;
    }
    SoundBgm_endCostumeLoad();
    costumeBgm_forgetName();
    bgm_clearAreaMusicName();
    playerVoice_reset();
    soundFilter_finish();
#ifndef VERSION_SCPS_15096
    genieSongs_delete();
#endif
    SoundBgm_shutDown();
    stageSounds_unload();
    sound_unloadResidentBanks();
    loadedMusicBanks_destroy();
    genieSongs_create();
#ifndef VERSION_SCPS_15096
    temp_s0_5 = D_00697D4C;
    if (temp_s0_5 != NULL) {
        SoundEffectManager_destruct(temp_s0_5);
        operator_delete(temp_s0_5);
    }
    D_00697D4C = NULL;
#endif
}
