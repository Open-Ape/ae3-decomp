#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A7228;
extern M2C_UNK *D_0072C978;
extern s8 D_0072CA90;

M2C_UNK **func_004A4EA8(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CA90 == 0) {
        D_0072C978 = &D_006A7228;
        D_0072CA90 = 1;
    }
    return &D_0072C978;
}
