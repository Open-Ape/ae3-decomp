#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **D_00693ED0;

/* The menu for saved games calls it when a game is loaded and the picture is black: play goes on in the last area. */
void MGSTitleScene_requestContinue(void) {
    M2C_FIELD(D_00693ED0, s32 *, 8) = (s32) (M2C_FIELD(D_00693ED0, s32 *, 8) | 2);
}
