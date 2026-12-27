#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

f32 *BarPart_getIfInReach(s32);
extern Entity *currentPlayer;
extern s128 D_00710DB0; /* After the grab delay expires, checks for a reachable bar with a grip below 90 percent of the way to the top. */
/* "bar_interface" */

s32 PlayerBody_canGrabBar(void *arg0) {
    f32 *temp_v0_2;
    BarPart *bar;
    s32 var_t7;
    s32 var_t7_2;
    s32 var_v0;

    var_t7 = 1;
    if (M2C_FIELD(arg0, f32 *, 0x834) != 0.0f) {
        var_t7 = 0;
    }
    var_v0 = 0;
    if (var_t7 & 0xFF) {
        bar = currentPlayer->vtable->query(currentPlayer, D_00710DB0);
        if ((bar != 0) && (temp_v0_2 = BarPart_getIfInReach(bar), var_t7_2 = 1, (temp_v0_2 != NULL))) {
            if (!(*temp_v0_2 < 0.9f)) {
                var_t7_2 = 0;
            }
            var_v0 = var_t7_2 & 0xFF;
        } else {
            var_v0 = 0;
        }
    }
    return var_v0;
}
