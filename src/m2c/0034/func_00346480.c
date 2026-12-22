#include "common.h"
#include "m2c_macros.h"

void *(***func_001652F0(M2C_UNK *))(M2C_UNK);       /* extern */
extern void *(**D_00698E48)(M2C_UNK *);

void func_00346480(void *arg0, s32 arg1, s128 arg2, s128 arg3) {
    M2C_FIELD(arg0, s128 *, 0x8E0) = arg2;
    M2C_FIELD(arg0, s128 *, 0x8F0) = arg3;
    arg1 |= M2C_FIELD(arg0, u8 *, 0x475);
    M2C_FIELD(arg0, u8 *, 0x475) = arg1;
}
