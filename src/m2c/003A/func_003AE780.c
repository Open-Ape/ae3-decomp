#include "common.h"
#include "m2c_macros.h"

void func_003AE780(void *arg0, s64 arg1) {
    M2C_FIELD(arg0, s64 *, 0x18) = (s64) ((M2C_FIELD(arg0, s64 *, 0x18) & ~0x20) | (arg1 << 5));
}
