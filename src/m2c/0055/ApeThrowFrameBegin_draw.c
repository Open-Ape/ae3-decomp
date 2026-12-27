#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_beginSection(M2C_UNK *, M2C_UNK);
s32 getSceneManager();
M2C_UNK SceneManager_draw(s32);
extern M2C_UNK D_00702DB8;

/* Runs first in the draw pass of each picture: starts its time measurement and draws all scenes with their models. */
void ApeThrowFrameBegin_draw(void) {
    profiler_beginSection(&D_00702DB8, 0x80000080);
    SceneManager_draw(getSceneManager());
}
