#include "common.h"
#include "m2c_macros.h"
#include "cinema_clock.h"

M2C_UNK cameraKeeper_showFrame(s32, s32);
M2C_UNK captionKeeper_showFrame(s32, s32);
M2C_UNK castKeeper_showFrame(s32, s32);
extern s32 D_006A5AA0;
extern s32 D_006A5AA4;
extern s32 D_006A5AB0;

/* Puts camera, actors and captions of the current film at one frame, without sounds; nothing calls it. */
void FilmList_showFrame(s32 arg0, s32 arg1) {
    s32 temp_t7;
    s32 var_s0;

    var_s0 = arg1;
    temp_t7 = D_006A59F8->frames - 1;
    var_s0 = (arg1 >= temp_t7) ? temp_t7 : var_s0;
    cameraKeeper_showFrame(D_006A5AA0, var_s0);
    castKeeper_showFrame(D_006A5AA4, var_s0);
    captionKeeper_showFrame(D_006A5AB0, var_s0);
    set_clock(var_s0 + 1);
}
