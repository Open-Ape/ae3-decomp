#include "common.h"
#include "m2c_macros.h"

void func_0026D228(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0);
    M2C_FIELD(arg0, void **, 4) = temp_t7;
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) M2C_FIELD(temp_t7, s32 *, 8);
    M2C_FIELD(arg0, void **, 8) = temp_t7;
    M2C_FIELD(arg0, void **, 0x10) = (void *) (temp_t7 + M2C_FIELD(temp_t7, s32 *, 4));
}
