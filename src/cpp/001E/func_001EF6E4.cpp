#include "common.h"
#include "placeholder.h"

extern u8 D_0072BFB4;

extern "C" u8 *func_001EF6E4(u8 *arg0) {
    u8 *temp_12;
    u8 *temp_15;

    temp_12 = FIELD(arg0, u8 *, 8);
    temp_15 = FIELD(temp_12, u8 *, 4);
    *(temp_15 + FIELD(temp_15, s32, -0xC)) = D_0072BFB4;
    return FIELD(temp_12, u8 *, 4);
}
