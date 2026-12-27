#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_kiz_Machine_dispatch(void *, M2C_UNK);

/* Requests Encounter when the flash from a nonfatal hit ends. */
void enemy_Camera_DamageFlashContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_kiz_Machine_dispatch(arg2, 3);
}
