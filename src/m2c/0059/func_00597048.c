#include "common.h"
#include "m2c_macros.h"

void func_00597048(void *arg0, s32 arg1) {
    void *temp_a0;

    if ((arg1 ^ 1) == 0) {
        temp_a0 = M2C_FIELD(arg0, void **, 0x60);
        if (temp_a0 != NULL) {
            M2C_FIELD(temp_a0, s32 *, 0xC8) = (s32) (M2C_FIELD(temp_a0, s32 *, 0xC8) - 1);
        }
    }
}
