#include "common.h"
#include "m2c_macros.h"

void func_00590B08(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x198) != 0) {
        M2C_FIELD(arg0, u8 *, 0x198) = 0U;
    }
}
