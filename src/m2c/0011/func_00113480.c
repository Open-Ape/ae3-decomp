#include "common.h"
#include "m2c_macros.h"

void *func_00207F78();                              /* extern */

s32 func_00113480(void) {
    return M2C_FIELD(func_00207F78(), s8 *, 7) - 0x31;
}
