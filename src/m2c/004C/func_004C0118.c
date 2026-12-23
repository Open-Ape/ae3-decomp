#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8BB8;
extern M2C_UNK *D_0072CDB0;
extern s8 D_0072CF80;

M2C_UNK **func_004C0118(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CF80 == 0) {
        D_0072CDB0 = &D_006A8BB8;
        D_0072CF80 = 1;
    }
    return &D_0072CDB0;
}
