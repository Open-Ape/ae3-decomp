#include "common.h"
#include "m2c_macros.h"

void func_001E49C0(void *arg0) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 0x18);
    M2C_FIELD(temp_t6, s32 *, 0x18) = 0;
    M2C_FIELD(temp_t6, s32 *, 0x70) = (s32) (M2C_FIELD(temp_t6, s32 *, 0x70) + 4);
}
