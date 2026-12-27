#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_ape_ufo_Machine_dispatch(void *, M2C_UNK);

/* Requests the UFO damage state when flinching begins. */
s32 enemy_MonkeyUfoHitLevel_enterFlinching(void *arg0) {
    zak_ape_ufo_Machine_dispatch(M2C_FIELD(arg0, void **, 4), 2);
    return 0;
}
