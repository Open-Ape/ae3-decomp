#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);

/* Reports an escape when the monkey has a pending parry and the player's aim score falls below its threshold. */
s32 CatchTarget_Monkey_breaksFree(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s32 *, 0x80) != 0) {
        if (M2C_FIELD(arg0, f32 *, 0x68) < M2C_FIELD(arg0, f32 *, 0x84)) {
            var_v0 = 1;
        }
    }
    return var_v0;
}
