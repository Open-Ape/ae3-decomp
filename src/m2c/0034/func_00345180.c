#include "common.h"
#include "m2c_macros.h"

s128 func_00345180(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x47D) == 0) {
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0x41C), s128 *, 0x20);
    }
    return M2C_ERROR(/* unknown instruction: por $v0, $zero, $zero */);
}
