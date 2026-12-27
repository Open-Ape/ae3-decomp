#include "common.h"
#include "m2c_macros.h"

/* Forwards each position refresh to the sight hook even when the entity has disappeared. */
void LockTarget_onRefresh(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void *), 0x10)(arg0);
}
