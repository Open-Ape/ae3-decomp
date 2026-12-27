#include "common.h"
#include "m2c_macros.h"

M2C_UNK CinemaState_construct();
s32 CinemaState_isSceneShown();
s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK profiler_beginSection();
s32 getSceneManager();
M2C_UNK SceneManager_draw();
M2C_UNK **operator_new();
extern M2C_UNK **D_006A5A98;
extern M2C_UNK D_006C50C8;

/* Draws the 3D scene of the film mode, unless the current step has switched it off. */
void CinemaFrameBegin_draw(void) {
    M2C_UNK **temp_v0;

    profiler_beginSection(&D_006C50C8, 0x80000080);
    if (D_006A5A98 == NULL) {
        temp_v0 = operator_new(0x14);
        CinemaState_construct(temp_v0);
        D_006A5A98 = temp_v0;
    }
    if (CinemaState_isSceneShown(D_006A5A98) != 0) {
        SceneManager_draw(getSceneManager());
    }
}
