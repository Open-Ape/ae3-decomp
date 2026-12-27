#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **playerDebug;

u8 playerDebug_isMenuOpen(void) {
    return M2C_FIELD(playerDebug, u8 *, 8);
}
