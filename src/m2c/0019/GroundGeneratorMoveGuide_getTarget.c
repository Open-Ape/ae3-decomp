#include "common.h"
#include "m2c_macros.h"

void *EntityHandle_get();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Returns the tracked entity's current position when the movement action asks for its target. */
s128 GroundGeneratorMoveGuide_getTarget(void *arg0) {
    return M2C_FIELD(EntityHandle_get(M2C_FIELD(arg0, s32 *, 4) + 0x510), s128 *, 0x30);
}
