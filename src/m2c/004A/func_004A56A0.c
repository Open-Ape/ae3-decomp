#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A7308;
extern M2C_UNK *D_0072CA78;
extern s8 D_0072CBD0;

M2C_UNK **func_004A56A0(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CBD0 == 0) {
        D_0072CA78 = &D_006A7308;
        D_0072CBD0 = 1;
    }
    return &D_0072CA78;
}
