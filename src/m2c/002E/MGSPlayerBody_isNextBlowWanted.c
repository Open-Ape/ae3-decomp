#include "common.h"
#include "m2c_macros.h"

/* Tells at the end of a punch or kick whether the right stick asked for the next blow of the series. */
s32 MGSPlayerBody_isNextBlowWanted(void *arg0) {
    return M2C_FIELD(arg0, u16 *, 0x6EC) == 3;
}
