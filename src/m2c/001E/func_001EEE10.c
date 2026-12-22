#include "common.h"
#include "m2c_macros.h"

void func_001EEE10(void *arg0) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 0x14);
    M2C_FIELD(temp_t6, s32 *, 4) = (s32) (M2C_FIELD(temp_t6, s32 *, 4) + 1);
}
