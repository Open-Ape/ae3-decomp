#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **playerDebug;

void PlayerDebugMenu_close(void) {
    M2C_FIELD(playerDebug, s8 *, 8) = 0;
}
