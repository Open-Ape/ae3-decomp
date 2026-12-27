#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_pow_Machine_dispatch(void *, M2C_UNK);

/* Requests Idle as soon as the loader enters Test. */
s32 PowerLoader_enterTest(s32 arg0, void *arg1) {
    zak_pow_Machine_dispatch(arg1, 7);
    return 0;
}
