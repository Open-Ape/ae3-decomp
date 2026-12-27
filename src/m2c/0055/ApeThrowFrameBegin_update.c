#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_beginSection(M2C_UNK *, M2C_UNK);
M2C_UNK Scene_preDraw(s32);
s32 getSceneManager();
s32 SceneManager_getFirst(s32);
M2C_UNK collisionWorld_clear();
extern M2C_UNK D_00702DB0;

/* Runs first in the update pass of each picture: starts its time measurement, empties the collision world and prepares
 * the models for drawing. */
void ApeThrowFrameBegin_update(void) {
    profiler_beginSection(&D_00702DB0, 0x80000080);
    collisionWorld_clear();
    Scene_preDraw(SceneManager_getFirst(getSceneManager()));
}
