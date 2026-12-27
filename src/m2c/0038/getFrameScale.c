#include "common.h"
#include "m2c_macros.h"

extern s32 game_tvSystem;
extern f32 game_pictureRate;

f32 getFrameScale(void) {
    f32 var_f1;

    var_f1 = 59.94f / game_pictureRate;
    if (game_tvSystem == 1) {
        var_f1 *= 0.96f;
    }
    return var_f1;
}
