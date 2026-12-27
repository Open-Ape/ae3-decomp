#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_btk_Machine_dispatch(void *, M2C_UNK);

/* Requests another idle cycle when the wandering move finishes. */
void enemy_Butanko_IdleMoveContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_btk_Machine_dispatch(arg2, 9);
}
