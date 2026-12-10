#include "common.h"
#include "placeholder.h"

extern u8 D_0072BFB4;

extern "C" u8 *func_0024F9E4(u8 **arg0) {
    u8 *temp_15;

    temp_15 = *arg0;
    *(temp_15 + FIELD(temp_15, s32, -0xC)) = D_0072BFB4;
    return *arg0;
}
