#include "common.h"
#include "m2c_macros.h"

M2C_UNK profiler_endFrame();
M2C_UNK screenShot_save(M2C_UNK);
extern s32 game_buildKind;
extern s32 D_00649714;

/* Saves the picture as a file when START of the second controller is pressed in a development build; called by main
 * after each picture. */
void debug_saveScreenShot(void) {
    if ((game_buildKind == 0) && (D_00649714 & 2)) {
        screenShot_save(0);
    }
    profiler_endFrame();
}
