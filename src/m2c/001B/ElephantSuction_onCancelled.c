#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_zou_Machine_dispatch(s32, M2C_UNK);

/* Is called when the sucking was broken off without a catch; the elephant walks towards its target again. */
s32 ElephantSuction_onCancelled(void *arg0) {
    zak_zou_Machine_dispatch(M2C_FIELD(arg0, s32 *, 4), 2);
    return 0;
}
