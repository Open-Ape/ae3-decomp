#include "common.h"
#include "m2c_macros.h"
void effects_setPaused();
void CatchTarget_end();

/* Tells all targets that the catch is over and lets paused effects run again. */
void CatchList_endAll(void *arg0) {
    s32 temp_t7;
    s32 var_s0;

    var_s0 = 0;
    if (M2C_FIELD(arg0, s32 *, 8) > 0) {
        do {
            temp_t7 = var_s0 * 4;
            var_s0 += 1;
            CatchTarget_end(*(s32 *)(temp_t7 + M2C_FIELD(arg0, s32 *, 4)));
        } while (var_s0 < M2C_FIELD(arg0, s32 *, 8));
    }
    effects_setPaused(0);
}
