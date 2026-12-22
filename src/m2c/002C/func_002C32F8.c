#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK *D_00693A1C;

void func_002C32F8(u8 value) {
    void *object = D_00693A1C;
    if (object != NULL) {
        if (value) M2C_FIELD(object, u32 *, 0x298) &= ~1U;
        else M2C_FIELD(object, u32 *, 0x298) |= 1;
    }
}
