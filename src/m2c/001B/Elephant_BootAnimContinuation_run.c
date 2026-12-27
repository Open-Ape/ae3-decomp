#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_zou_Machine_dispatch(void *, M2C_UNK);

/* When the wake-up motion ends, allows hit reactions again and requests the next strategy. */
void Elephant_BootAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg2, s8 *, 0x6ED) = 0;
    zak_zou_Machine_dispatch(arg2, 9);
}
