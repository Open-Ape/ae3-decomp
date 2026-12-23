#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9450;
extern s8 D_0072D2E8;
extern M2C_UNK *D_0072D340;

M2C_UNK **func_004BAF50(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D2E8 == 0) {
        D_0072D340 = &D_006A9450;
        D_0072D2E8 = 1;
    }
    return &D_0072D340;
}
