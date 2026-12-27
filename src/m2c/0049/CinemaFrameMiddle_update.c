#include "common.h"
#include "m2c_macros.h"

M2C_UNK cameraKeeper_applyToView();
M2C_UNK castKeeper_preDraw();
M2C_UNK CinemaDebug_update();
M2C_UNK CinemaState_construct();
void CinemaState_runPhase(void *, s32);
s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK FilmEffect_update();
M2C_UNK **operator_new();
M2C_UNK **filmEffect_getInstance();
extern s32 D_006318B4;
extern s32 D_006318B8;
extern s32 D_006318D0;
extern M2C_UNK **D_006A5A98;

/* Runs the current step in phase 1, where steps read the pad, then hands over the camera and places the actors. */
void CinemaFrameMiddle_update(void) {
    M2C_UNK **temp_v0;

    if (D_006A5A98 == NULL) {
        temp_v0 = operator_new(0x14);
        CinemaState_construct(temp_v0);
        D_006A5A98 = temp_v0;
    }
    CinemaState_runPhase(D_006A5A98, 1);
    cameraKeeper_applyToView(D_006318B4);
    castKeeper_preDraw(D_006318B8);
    FilmEffect_update(filmEffect_getInstance(0));
    CinemaDebug_update(D_006318D0);
}
