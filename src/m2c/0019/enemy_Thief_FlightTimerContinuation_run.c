#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_dro_Machine_dispatch(void *, M2C_UNK);

/* Requests teleportation when the flight timer expires. */
void enemy_Thief_FlightTimerContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_dro_Machine_dispatch(arg2, 0xC);
}
