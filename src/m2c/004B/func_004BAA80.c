#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8C68;
extern s8 D_0072CDA8;
extern M2C_UNK *D_0072CFB0;

M2C_UNK **func_004BAA80(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CDA8 == 0) {
        D_0072CFB0 = &D_006A8C68;
        D_0072CDA8 = 1;
    }
    return &D_0072CFB0;
}
