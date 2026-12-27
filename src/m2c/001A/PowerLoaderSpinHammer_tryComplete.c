#include "common.h"
#include "m2c_macros.h"

/* Clears the hit reaction guard and allows the hammer spin to finish. */
s32 PowerLoaderSpinHammer_tryComplete(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x6FD) = 0;
    return 1;
}
