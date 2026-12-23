#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA548;
extern s8 D_0072CCB8;
extern M2C_UNK *D_0072D1B0;

M2C_UNK **func_004BE950(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CCB8 == 0) {
        D_0072D1B0 = &D_006AA548;
        D_0072CCB8 = 1;
    }
    return &D_0072D1B0;
}
