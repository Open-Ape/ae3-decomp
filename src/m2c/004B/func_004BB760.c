#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9350;
extern s8 D_0072C990;
extern M2C_UNK *D_0072D038;

M2C_UNK **func_004BB760(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C990 == 0) {
        D_0072D038 = &D_006A9350;
        D_0072C990 = 1;
    }
    return &D_0072D038;
}
