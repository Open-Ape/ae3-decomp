#include "common.h"
#include "m2c_macros.h"

s32 player_isGirlInStory();

/* Returns the full mentality of a kind of monkey; if the girl is played in the story it is a quarter higher. */
f32 monkeyProfile_getMentality(void *arg0) {
    f32 var_f0;

    if (player_isGirlInStory() != 0) {
        var_f0 = M2C_FIELD(arg0, f32 *, 0x358) * 1.25f;
    } else {
        var_f0 = M2C_FIELD(arg0, f32 *, 0x358);
    }
    return var_f0;
}
