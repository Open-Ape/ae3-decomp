#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A7068;
extern s8 D_0072C940;
extern M2C_UNK *D_0072CB60;

M2C_UNK **func_004A3A6C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C940 == 0) {
        D_0072CB60 = &D_006A7068;
        D_0072C940 = 1;
    }
    return &D_0072CB60;
}
