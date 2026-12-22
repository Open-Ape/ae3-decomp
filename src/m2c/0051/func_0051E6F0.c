#include "common.h"
#include "m2c_macros.h"

void func_0051E6F0(void *arg0, s64 arg1) {
    if (M2C_FIELD(arg0, u8 *, 0x351) == 0) {
        if (arg1 == 0x80) {
            M2C_FIELD(arg0, s64 *, 0x158) = 0x28;
            return;
        }
        M2C_FIELD(arg0, s64 *, 0x158) = (s64) ((arg1 << 0x20) | 0x64);
    }
}
