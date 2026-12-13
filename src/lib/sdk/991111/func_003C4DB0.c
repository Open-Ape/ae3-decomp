#include "common.h"
#include "m2c_macros.h"

s32 func_003C4DB0(s32 arg0) {
    u32 temp_a0;

    temp_a0 = arg0 & 0xFF;
    return (((temp_a0 / 10U) * 6) + temp_a0) & 0xFF;
}
