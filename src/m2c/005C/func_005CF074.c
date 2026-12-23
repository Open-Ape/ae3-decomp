#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
extern s128 D_007173A0;

s32 func_005CF074(s32 arg0) {
    s32 var_s0;

    var_s0 = arg0;
    Octaword_fromText(arg0, &D_007173A0);
    return var_s0;
}
