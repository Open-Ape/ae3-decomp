#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A6ED0;
extern s8 D_0072C898;
extern M2C_UNK *D_0072C9A0;

M2C_UNK **func_004A0EE0(void) {
    if (D_0072C898 == 0) {
        D_0072C9A0 = &D_006A6ED0;
        D_0072C898 = 1;
    }
    return &D_0072C9A0;
}
