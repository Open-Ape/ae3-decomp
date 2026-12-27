#include "common.h"
#include "m2c_macros.h"

M2C_UNK debugCamera_updateDisplay();
M2C_UNK cameras_step();
extern s32 game_buildKind;

/* Moves all cameras on; unless game_buildKind is 2, it also runs the debug display of the camera. */
void CameraSceneProcess_step(void) {
    cameras_step();
    if (game_buildKind != 2) {
        debugCamera_updateDisplay();
    }
}
