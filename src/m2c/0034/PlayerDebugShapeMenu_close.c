#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **playerDebug;

void PlayerDebugShapeMenu_close(void) {
    M2C_FIELD(playerDebug, s32 *, 4) = 0;
}
