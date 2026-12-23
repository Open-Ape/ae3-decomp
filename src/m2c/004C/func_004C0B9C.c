#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA268;
extern s8 D_0072CCB0;
extern M2C_UNK *D_0072CF38;

M2C_UNK **func_004C0B9C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CCB0 == 0) {
        D_0072CF38 = &D_006AA268;
        D_0072CCB0 = 1;
    }
    return &D_0072CF38;
}
