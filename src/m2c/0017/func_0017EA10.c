#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A6AA8;
extern M2C_UNK D_006A7968;
extern s8 D_0072C8E8;
extern M2C_UNK *D_0072CB88;

void func_0017EA10(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A7968;
    if (D_0072C8E8 == 0) {
        D_0072CB88 = &D_006A6AA8;
        D_0072C8E8 = 1;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 8) = &D_0072CB88;
}
