#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA650;
extern s8 D_0072C908;
extern M2C_UNK *D_0072CE48;

M2C_UNK **func_004BE4B8(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C908 == 0) {
        D_0072CE48 = &D_006AA650;
        D_0072C908 = 1;
    }
    return &D_0072CE48;
}
