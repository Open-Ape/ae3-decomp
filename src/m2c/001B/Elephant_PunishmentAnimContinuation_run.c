#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_zou_Machine_dispatch(void *, M2C_UNK);

/* Is called when the motions of the state punishment are over; lets the elephant choose its next action. */
void Elephant_PunishmentAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_zou_Machine_dispatch(arg2, 9);
}
