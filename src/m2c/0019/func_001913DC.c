#include "common.h"
#include "m2c_macros.h"

void func_001913DC(void *arg0) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_t6, s32 *, 0x764) = (s32) (M2C_FIELD(temp_t6, s32 *, 0x764) + 1);
}
