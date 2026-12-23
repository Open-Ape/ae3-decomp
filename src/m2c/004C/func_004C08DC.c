#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA758;
extern s8 D_0072C860;
extern M2C_UNK *D_0072CE10;

M2C_UNK **func_004C08DC(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C860 == 0) {
        D_0072CE10 = &D_006AA758;
        D_0072C860 = 1;
    }
    return &D_0072CE10;
}
