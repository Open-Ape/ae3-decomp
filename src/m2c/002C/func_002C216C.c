#include "common.h"
#include "m2c_macros.h"

extern void *D_00693A18;

s32 func_002C216C(void) {
    return (u16) M2C_FIELD(D_00693A18, u16 *, 0x198) >= 0xBU;
}
