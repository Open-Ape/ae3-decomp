#include "common.h"
#include "m2c_macros.h"

void *func_001E7CF4(void *arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0xC);
    return temp_v0 + M2C_FIELD(temp_v0, s32 *, 0x20) + M2C_FIELD(arg1, s32 *, 4);
}
