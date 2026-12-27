#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
extern s128 D_007173A0;

/* Gives the name of this kind of view as a 32 character name. */
s32 DefaultCameraProcess_getName(s32 arg0) {
    s32 var_s0;

    var_s0 = arg0;
    Octaword_fromText(arg0, &D_007173A0);
    return var_s0;
}
