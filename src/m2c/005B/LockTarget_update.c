#include "common.h"
#include "m2c_macros.h"

/* Passes each target update to the derived behavior, which advances the sight timer for a homing target. */
void LockTarget_update(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void *), 0x14)(arg0);
}
