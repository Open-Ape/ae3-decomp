#include "common.h"
#include "m2c_macros.h"

void func_0020AF68(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x4C) != 2) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 0x10)(arg0);
        M2C_FIELD(arg0, s32 *, 0x4C) = 2;
    }
}
