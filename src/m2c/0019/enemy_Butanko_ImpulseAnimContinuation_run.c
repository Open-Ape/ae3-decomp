#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_btk_Machine_dispatch();
M2C_UNK enemy_Butanko_finishDestruction();

/* When the impulse animation ends, finishes destruction in mode 2 and requests escape in other modes. */
void enemy_Butanko_ImpulseAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    if (M2C_FIELD(arg2, s32 *, 0x7B8) == 2) {
        enemy_Butanko_finishDestruction(arg2 + 0x10);
        return;
    }
    zak_btk_Machine_dispatch(arg2, 7);
}
