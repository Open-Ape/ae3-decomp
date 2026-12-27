#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* When the escape animation ends, requests collection if the player hit succeeded and advances the sequence otherwise. */
void enemy_Thief_EscapeAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_dro_Machine_dispatch(arg2, (M2C_FIELD(arg2, u8 *, 0x761) != 0) ? 3 : 0xB);
    return;
}
