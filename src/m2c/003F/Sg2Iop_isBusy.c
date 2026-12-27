#include "common.h"
#include "m2c_macros.h"

M2C_UNK sceSifCheckStatRpc(M2C_UNK *);
extern M2C_UNK D_0074B240;

/* Tells whether the last remote call to the sound driver is still running; the sound tick is skipped while it is. */
s32 Sg2Iop_isBusy(void) {
    return sceSifCheckStatRpc(&D_0074B240);
}
