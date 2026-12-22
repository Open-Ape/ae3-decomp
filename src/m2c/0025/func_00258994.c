#include "common.h"
#include "m2c_macros.h"

void func_00258994(void *object, s32 enabled, s32 flags) {
    if (enabled) {
        if ((M2C_FIELD(object, s32 *, 0xA8) ^ 3) | flags) {
            M2C_FIELD(object, s32 *, 0xA4) = 0;
            M2C_FIELD(object, s32 *, 0xA8) = 1;
        }
    } else if (M2C_FIELD(object, s32 *, 0xA8) | flags) {
        M2C_FIELD(object, s32 *, 0xA4) = 0;
        M2C_FIELD(object, s32 *, 0xA8) = 4;
    }
}
