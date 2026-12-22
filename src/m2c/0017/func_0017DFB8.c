#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A6AA8;
extern M2C_UNK D_006A7A18;
extern s8 D_0072C900;
extern M2C_UNK *D_0072CC68;

void func_0017DFB8(void *arg0) {
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A7A18;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    if (D_0072C900 == 0) {
        D_0072CC68 = &D_006A6AA8;
        D_0072C900 = 1;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 4) = &D_0072CC68;
}
