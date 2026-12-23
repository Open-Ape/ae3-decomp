#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A90B8;
extern s8 D_0072CC90;
extern M2C_UNK *D_0072D210;

M2C_UNK **func_004B5C78(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CC90 == 0) {
        D_0072D210 = &D_006A90B8;
        D_0072CC90 = 1;
    }
    return &D_0072D210;
}
