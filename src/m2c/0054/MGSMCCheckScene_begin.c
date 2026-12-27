#include "common.h"
#include "m2c_macros.h"

M2C_UNK fontFiles_onPlayModeChosen();
M2C_UNK stageFiles_loadDirectory();
void screenFade_fromBlack(f32);
M2C_UNK stickInputs_initialize();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK spriteLayers_create();
s32 mgsMemoryCheck_create();
void *mgsTasks_create();
M2C_UNK MemoryManager_pushGroup();
extern M2C_UNK D_006F9840;
extern M2C_UNK D_006F9850;

/* Loads the title files, starts reading the sticks and makes the task that checks the memory card. */
void MGSMCCheckScene_begin(void *arg0) {
    s32 temp_v0;
    void *var_s0;

    var_s0 = arg0;
    fontFiles_onPlayModeChosen(2);
    MemoryManager_pushGroup(&D_006F9840);
    stageFiles_loadDirectory(&D_006F9850);
    screenFade_fromBlack(0.0f);
    stickInputs_initialize();
    spriteLayers_create(0x1B, 0x20, 0x40);
    temp_v0 = mgsTasks_create();
    M2C_FIELD(var_s0, s32 *, 8) = temp_v0;
    M2C_FIELD(var_s0, s32 *, 0xC) = mgsMemoryCheck_create(temp_v0);
}
