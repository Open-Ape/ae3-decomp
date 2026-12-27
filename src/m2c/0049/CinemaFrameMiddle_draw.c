#include "common.h"
#include "m2c_macros.h"

M2C_UNK castKeeper_draw();
M2C_UNK CinemaDebug_draw();
M2C_UNK CinemaState_construct();
void CinemaState_runPhase(void *, s32);
s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK spriteLayers_draw();
M2C_UNK FilmEffect_draw();
M2C_UNK **operator_new();
M2C_UNK **filmEffect_getInstance();
extern s32 D_006318B8;
extern s32 D_006318D0;
extern M2C_UNK **D_006A5A98;

/* Runs the current step in phase 2, where steps draw, then draws the actors, the film effect and all sprite layers. */
void CinemaFrameMiddle_draw(void) {
    M2C_UNK **temp_v0;

    if (D_006A5A98 == NULL) {
        temp_v0 = operator_new(0x14);
        CinemaState_construct(temp_v0);
        D_006A5A98 = temp_v0;
    }
    CinemaState_runPhase(D_006A5A98, 2);
    castKeeper_draw(D_006318B8);
    FilmEffect_draw(filmEffect_getInstance(0));
    CinemaDebug_draw(D_006318D0);
    spriteLayers_draw();
}
