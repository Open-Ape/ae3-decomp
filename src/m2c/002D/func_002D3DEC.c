#include "common.h"
#include "m2c_macros.h"

extern void *D_00693CDC;

s32 func_002D3DEC(void) {
    return (u16) M2C_FIELD(D_00693CDC, u16 *, 0xE0) >= 5U;
}
