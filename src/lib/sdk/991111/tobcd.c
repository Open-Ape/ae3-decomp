#include "common.h"
#include "m2c_macros.h"

u8 tobcd(u8 arg0) {
    u32 temp_a0;

    temp_a0 = arg0;
    return (((temp_a0 / 10U) * 6) + temp_a0) & 0xFF;
}
