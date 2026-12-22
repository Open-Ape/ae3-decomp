#include "common.h"
#include "m2c_macros.h"

void func_00619714(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x98) != 0) {
        M2C_FIELD(arg0, u8 *, 0x98) = 0U;
        s128 a = M2C_FIELD(arg0, s128 *, 0xA0);
        s128 b = M2C_FIELD(arg0, s128 *, 0xB0);
        M2C_FIELD(arg0, s128 *, 0x40) = b;
        M2C_FIELD(arg0, s128 *, 0x30) = a;
    }
}
