#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_kiz_Machine_dispatch(void *, M2C_UNK);

/* Requests Idle again when the camera finishes an idle movement. */
void enemy_Camera_IdleMoveContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_kiz_Machine_dispatch(arg2, 6);
}
