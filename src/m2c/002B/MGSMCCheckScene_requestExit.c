#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **D_006939C8;

/* Tells the scene that the player does not want to play without a usable memory card and goes back to the hub. */
void MGSMCCheckScene_requestExit(void) {
    if (D_006939C8 != NULL) {
        M2C_FIELD(D_006939C8, s32 *, 0x10) = 2;
    }
}
