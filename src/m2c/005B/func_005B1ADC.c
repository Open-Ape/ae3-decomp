#include "common.h"
#include "m2c_macros.h"

void func_005B1ADC(void *arg0, s32 arg1) {
    void *temp_t6;

    if ((arg1 ^ 1) == 0) {
        temp_t6 = M2C_FIELD(arg0, void **, 0x60);
        M2C_FIELD(temp_t6, s32 *, 0xC8) = (s32) (M2C_FIELD(temp_t6, s32 *, 0xC8) - 1);
    }
}
