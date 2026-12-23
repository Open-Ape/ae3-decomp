#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8AB0;
extern s8 D_0072CE68;
extern M2C_UNK *D_0072D108;

M2C_UNK **func_004BDFD0(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CE68 == 0) {
        D_0072D108 = &D_006A8AB0;
        D_0072CE68 = 1;
    }
    return &D_0072D108;
}
