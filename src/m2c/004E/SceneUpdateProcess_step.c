#include "common.h"
#include "m2c_macros.h"

s32 sceneUpdate_isRunning();
M2C_UNK Scene_update(s32);
s32 getSceneManager();
s32 SceneManager_getFirst(s32);
extern u8 D_00635548;

/* Moves the weather and the animations of the scene on by one frame, unless the game is stopped by a debug tool or the
 * stage holds them. */
void SceneUpdateProcess_step(void) {
    if ((D_00635548 == 0) && (sceneUpdate_isRunning() != 0)) {
        Scene_update(SceneManager_getFirst(getSceneManager()));
    }
}
