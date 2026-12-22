#include "common.h"
#include "m2c_macros.h"

extern void *D_00693CCC;

s32 func_002D2D74(void) {
    return (u16) M2C_FIELD(D_00693CCC, u16 *, 0x564) >= 6U;
}
