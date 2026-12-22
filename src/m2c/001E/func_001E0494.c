#include "common.h"
#include "m2c_macros.h"

void func_001E0494(void *arg0, s32 arg1, s32 arg2) {
    if (arg1 != 0x7FFFFFFF) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), s32 *, 0) = arg1;
    }
    if (arg2 != 0x7FFFFFFF) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), s32 *, 4) = arg2;
    }
}
