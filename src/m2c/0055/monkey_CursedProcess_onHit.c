#include "common.h"
#include "m2c_macros.h"

/* Takes every hit on the cursed monkey and remembers it; the update then makes it cry out and spin faster as soon as
 * its trigger is on. */
s32 monkey_CursedProcess_onHit(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x8C) = 1;
    return 1;
}
