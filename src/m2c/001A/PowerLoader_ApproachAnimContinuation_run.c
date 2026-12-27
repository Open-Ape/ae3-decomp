#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_pow_Machine_dispatch(void *, M2C_UNK);

/* Requests the next sequence step when the approach animation finishes. */
void PowerLoader_ApproachAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_pow_Machine_dispatch(arg2, 0xA);
}
