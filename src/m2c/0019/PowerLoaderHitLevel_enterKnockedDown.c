#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_pow_Machine_dispatch(void *, M2C_UNK);

/* Clears the accumulated hit amount and requests Damage when the hit reaction enters KnockedDown. */
s32 PowerLoaderHitLevel_enterKnockedDown(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    zak_pow_Machine_dispatch(M2C_FIELD(arg0, void **, 4), 2);
    return 0;
}
