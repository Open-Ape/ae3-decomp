#include "common.h"
#include "m2c_macros.h"

void func_00434040(void *arg0, void *arg1) {
    void **temp_t7;

    if (arg1 != NULL) {
        temp_t7 = (M2C_FIELD(arg1, s32 *, 4) * 4) + M2C_FIELD(arg0, s32 *, 0x4C);
        M2C_FIELD(arg1, void **, 0) = (void *) *temp_t7;
        *temp_t7 = arg1;
    }
}
