#include "common.h"
#include "m2c_macros.h"

/* Passes every target to the supplied object in list order, probably for a list of locked targets. */
void LockList_forEach(void *arg0, M2C_UNK (***arg1)(M2C_UNK, s32)) {
    s32 *temp_t7;
    s32 var_s0;

    var_s0 = 0;
    if (M2C_FIELD(arg0, s32 *, 8) > 0) {
        do {
            temp_t7 = (var_s0 * 4) + M2C_FIELD(arg0, s32 *, 4);
            var_s0 += 1;
            (**arg1)(arg1, *temp_t7);
        } while (var_s0 < M2C_FIELD(arg0, s32 *, 8));
    }
}
