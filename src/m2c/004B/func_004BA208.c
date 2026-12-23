#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A96E8;
extern s8 D_0072CC28;
extern M2C_UNK *D_0072CFA8;

M2C_UNK **func_004BA208(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CC28 == 0) {
        D_0072CFA8 = &D_006A96E8;
        D_0072CC28 = 1;
    }
    return &D_0072CFA8;
}
