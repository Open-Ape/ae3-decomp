#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8E20;
extern s8 D_0072CC08;
extern M2C_UNK *D_0072CF60;

M2C_UNK **func_004B6F94(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CC08 == 0) {
        D_0072CF60 = &D_006A8E20;
        D_0072CC08 = 1;
    }
    return &D_0072CF60;
}
