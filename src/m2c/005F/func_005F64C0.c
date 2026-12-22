#include "common.h"
#include "m2c_macros.h"

s32 func_0037E060(s32, M2C_UNK *);                  /* extern */
extern M2C_UNK D_0071ACF0;
extern M2C_UNK D_0071ACF8;

void func_005F64C0(void *arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x40C;
    if (func_0037E060(temp_s0, &D_0071ACF0) != 0) {
        M2C_FIELD(arg0, s8 *, 0x470) = 0;
    } else if (func_0037E060(temp_s0, &D_0071ACF8) != 0) {
        M2C_FIELD(arg0, s8 *, 0x470) = 1;
    }
}
