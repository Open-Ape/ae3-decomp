#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8C10;
extern s8 D_0072CEF0;
extern M2C_UNK *D_0072D030;

M2C_UNK **func_004B7474(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CEF0 == 0) {
        D_0072D030 = &D_006A8C10;
        D_0072CEF0 = 1;
    }
    return &D_0072D030;
}
