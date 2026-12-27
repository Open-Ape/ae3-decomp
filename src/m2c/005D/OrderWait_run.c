#include "common.h"
#include "m2c_macros.h"

extern f32 game_pictureTime;

/* Adds the time of a picture and ends the order when the wanted number of seconds is over. */
s32 OrderWait_run(void *arg0) {
    f32 temp_f0;
    s32 var_v0;

    var_v0 = 1;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x48) + game_pictureTime;
    M2C_FIELD(arg0, f32 *, 0x48) = temp_f0;
    if (!(M2C_FIELD(arg0, f32 *, 0x44) <= temp_f0)) {
        var_v0 = 0;
    }
    return var_v0;
}
