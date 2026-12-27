#include "common.h"
#include "m2c_macros.h"

M2C_UNK CatchTarget_giveResult();

/* Sends the same catch request and attachment to every target, allowing each monkey to use its own catch kind for a
 * zero request. */
void CatchList_giveResult(void *arg0, s32 arg1, s32 arg2) {
    s32 *temp_t7;
    s32 var_s0;

    var_s0 = 0;
    if (M2C_FIELD(arg0, s32 *, 8) > 0) {
        do {
            temp_t7 = (var_s0 * 4) + M2C_FIELD(arg0, s32 *, 4);
            var_s0 += 1;
            CatchTarget_giveResult(*temp_t7, arg1, arg2);
        } while (var_s0 < M2C_FIELD(arg0, s32 *, 8));
    }
}
