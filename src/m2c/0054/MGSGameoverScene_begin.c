#include "common.h"
#include "m2c_macros.h"
#include "game/mgs/MGSGameoverScene.h"

M2C_UNK stageFiles_loadDirectory(M2C_UNK *);
M2C_UNK screenFade_fromLast(f32);
M2C_UNK mgsGameoverScreen_create(s32);
void *mgsTasks_create();
M2C_UNK MemoryManager_pushGroup(M2C_UNK *);
extern M2C_UNK D_006F9550;
extern M2C_UNK D_006F9560;

/* Loads the game over files, fades in within 0.1 seconds and starts the screen with the choice between continue and
 * exit. */
void MGSGameoverScene_begin(MGSGameoverScene *self) {
    s32 temp_v0;

    MemoryManager_pushGroup(&D_006F9550);
    stageFiles_loadDirectory(&D_006F9560);
    screenFade_fromLast(0.1f);
    temp_v0 = mgsTasks_create();
    *(s32 *)&self->task = temp_v0;
    mgsGameoverScreen_create(temp_v0);
    self->step = 0;
}
