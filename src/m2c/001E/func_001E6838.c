#include "common.h"
#include "m2c_macros.h"

void func_001E6838(void *arg0) {
    void *temp_t5;

    temp_t5 = M2C_FIELD(arg0, void **, 0x18);
    M2C_FIELD(temp_t5, s32 *, 0x70) = (s32) (M2C_FIELD(temp_t5, s32 *, 0x70) + 4);
    M2C_FIELD(temp_t5, s32 *, 0x8C) = (s32) (M2C_FIELD(temp_t5, s32 *, 0x8C) + 4);
}
