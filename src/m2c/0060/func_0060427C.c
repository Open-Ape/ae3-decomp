#include "common.h"
#include "m2c_macros.h"

void func_0060427C(void *arg0) {
    void *temp_t5;

    temp_t5 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_t5, s32 *, 0xE0) = (s32) (M2C_FIELD(temp_t5, s32 *, 0xE0) - 1);
    M2C_FIELD(temp_t5, s32 *, 0x68) = (s32) (M2C_FIELD(temp_t5, s32 *, 0x68) - 1);
}
