#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_beginSection(M2C_UNK *, M2C_UNK);
M2C_UNK Scene_update(s32);
s32 getSceneManager();
s32 SceneManager_getFirst(s32);
extern M2C_UNK D_00702DC0;

/* Runs first in the step pass of each picture: starts its time measurement and updates the models of the scene. */
void ApeThrowFrameBegin_step(void) {
    profiler_beginSection(&D_00702DC0, 0x80000080);
    Scene_update(SceneManager_getFirst(getSceneManager()));
}
