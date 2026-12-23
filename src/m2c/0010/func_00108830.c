#include "common.h"
#include "m2c_macros.h"

void **getPlayer();

s128 func_00108830(void) {
    return M2C_FIELD(getPlayer(), s128 *, 0x30);
}
