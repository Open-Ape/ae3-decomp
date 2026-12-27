#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_ios_base_Init_construct(M2C_UNK *);
M2C_UNK std_ios_base_Init_destruct(M2C_UNK *);
extern M2C_UNK D_0073B4A0;

/* Start and end of the static object of this file, the counter that keeps the C++ streams ready. */
void objectCreate_initStatics(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg1 ^ 0xFFFF;
    if ((temp_s0 | (arg0 ^ 1)) == 0) {
        std_ios_base_Init_construct(&D_0073B4A0);
    }
    if ((temp_s0 | arg0) == 0) {
        std_ios_base_Init_destruct(&D_0073B4A0);
    }
}
