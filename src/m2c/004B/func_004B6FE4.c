#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8DC8;
extern s8 D_0072CC50;
extern M2C_UNK *D_0072CED8;

M2C_UNK **func_004B6FE4(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CC50 == 0) {
        D_0072CED8 = &D_006A8DC8;
        D_0072CC50 = 1;
    }
    return &D_0072CED8;
}
