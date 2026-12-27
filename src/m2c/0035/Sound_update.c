#include "common.h"
#include "m2c_macros.h"

M2C_UNK SoundEffectManager_update(s32);
void soundFilter_update();
M2C_UNK SoundConfig_update(s32);
M2C_UNK SpuLocalMemory_update(s32);
M2C_UNK SpuCache_updateLoad(s32);
M2C_UNK SpuCache_updateExchange(s32, M2C_UNK);
M2C_UNK SoundBdLoader_update(s32, M2C_UNK);
M2C_UNK Sg2Sep_noteGameFrame();
extern s32 D_00697D4C;
extern void *D_00697F10;
extern s32 D_006981A8;
extern s32 D_006981C8;
extern s32 D_006981D0;
extern s32 D_006981D8;

/* Advances all parts of the sound system once per picture: loading of samples, running effects and volumes. */
void Sound_update(void) {
    M2C_FIELD(D_00697F10, s32 *, 0x10) = (s32) (M2C_FIELD(D_00697F10, s32 *, 0x10) + 1);
    Sg2Sep_noteGameFrame();
#ifdef VERSION_SCPS_15096
    SpuCache_updateExchange(D_006981D0, 0);
    SpuCache_updateLoad(D_006981D0);
    SoundBdLoader_update(D_006981D8, 0);
    SoundEffectManager_update(D_00697D4C);
    SpuLocalMemory_update(D_006981C8);
    SoundConfig_update(D_006981A8);
#else
    if (D_006981D0 != 0) {
        SpuCache_updateExchange(D_006981D0, 0);
        SpuCache_updateLoad(D_006981D0);
    }
    if (D_006981D8 != 0) {
        SoundBdLoader_update(D_006981D8, 0);
    }
    if (D_00697D4C != 0) {
        SoundEffectManager_update(D_00697D4C);
    }
    if (D_006981C8 != 0) {
        SpuLocalMemory_update(D_006981C8);
    }
    if (D_006981A8 != 0) {
        SoundConfig_update(D_006981A8);
    }
#endif
    soundFilter_update();
}
