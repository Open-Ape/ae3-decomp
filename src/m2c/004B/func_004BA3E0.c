#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9638;
extern s8 D_0072CC18;
extern M2C_UNK *D_0072CF70;

M2C_UNK **func_004BA3E0(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CC18 == 0) {
        D_0072CF70 = &D_006A9638;
        D_0072CC18 = 1;
    }
    return &D_0072CF70;
}
