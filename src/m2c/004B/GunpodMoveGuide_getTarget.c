#include "common.h"
#include "m2c_macros.h"

/* Supplies the guide's stored destination when the gunpod movement action requests a target. */
s128 GunpodMoveGuide_getTarget(void *arg0) {
    return M2C_FIELD(arg0, s128 *, 0x10);
}
