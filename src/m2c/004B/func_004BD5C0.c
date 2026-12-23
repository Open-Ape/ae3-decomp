#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9EE0;
extern s8 D_0072CC40;
extern M2C_UNK *D_0072CF98;

M2C_UNK **func_004BD5C0(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CC40 == 0) {
        D_0072CF98 = &D_006A9EE0;
        D_0072CC40 = 1;
    }
    return &D_0072CF98;
}
