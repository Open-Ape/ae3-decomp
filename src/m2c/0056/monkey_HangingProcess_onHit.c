#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Takes a hit on a hanging monkey, which the next update answers; further hits are not taken until the hurt motion is
 * over. */
s32 monkey_HangingProcess_onHit(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x59) == 0) {
        M2C_FIELD(arg0, u8 *, 0x59) = 1U;
        return 1;
    }
    return 0;
}
