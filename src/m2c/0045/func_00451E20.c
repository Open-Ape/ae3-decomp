#include "common.h"
#include "m2c_macros.h"

s32 EntityHandle_isValid(s32);

void func_00451E20(void *arg0) {
    if (EntityHandle_isValid(arg0 + 8) != 0) {
        *M2C_FIELD(arg0, s8 **, 0x10) = 1;
    }
}
