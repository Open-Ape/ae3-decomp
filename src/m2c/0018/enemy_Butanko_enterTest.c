#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_btk_Machine_dispatch(void *, M2C_UNK);

/* Requests a return to idle on entry to the test state. */
s32 enemy_Butanko_enterTest(s32 arg0, void *arg1) {
    zak_btk_Machine_dispatch(arg1, 9);
    return 0;
}
