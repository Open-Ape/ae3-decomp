#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A6AA8;
extern M2C_UNK D_006A78A0;
extern s8 D_0072C850;
extern M2C_UNK *D_0072CC60;

void func_0017F0E8(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A78A0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    if (D_0072C850 == 0) {
        D_0072CC60 = &D_006A6AA8;
        D_0072C850 = 1;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 8) = &D_0072CC60;
}
