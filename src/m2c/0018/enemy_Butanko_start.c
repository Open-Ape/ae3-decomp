#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_btk_Machine_dispatch(void *, M2C_UNK);

/* Resets the sequence cursor and requests idle when the process starts. */
s32 enemy_Butanko_start(void **arg0, void *arg1) {
    M2C_FIELD(*arg0, M2C_UNK (**)(void **), 0xC4)(arg0);
    zak_btk_Machine_dispatch(arg1, 9);
    return 0;
}
