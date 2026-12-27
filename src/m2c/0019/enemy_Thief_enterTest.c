#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_dro_Machine_dispatch(void *, M2C_UNK);

/* Requests a return to idle on entry to the test state. */
s32 enemy_Thief_enterTest(s32 arg0, void *arg1) {
    zak_dro_Machine_dispatch(arg1, 0xA);
    return 0;
}
