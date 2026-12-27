#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_pow_Machine_dispatch(void *, M2C_UNK);

/* Requests Idle when the appearance jump finishes. */
void PowerLoader_AppearanceJumpContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_pow_Machine_dispatch(arg2, 7);
}
