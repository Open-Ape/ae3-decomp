#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_kiz_Machine_dispatch(void *, M2C_UNK);

/* Requests Idle when the camera enemy's state machine starts. */
s32 enemy_Camera_start(s32 arg0, void *arg1) {
    zak_kiz_Machine_dispatch(arg1, 6);
    return 0;
}
