#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA3C8;
extern s8 D_0072CAD0;
extern M2C_UNK *D_0072D240;

M2C_UNK **func_004BB800(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CAD0 == 0) {
        D_0072D240 = &D_006AA3C8;
        D_0072CAD0 = 1;
    }
    return &D_0072D240;
}
