#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8E78;
extern M2C_UNK *D_0072D020;
extern s8 D_0072D170;

M2C_UNK **func_004B9AD8(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D170 == 0) {
        D_0072D020 = &D_006A8E78;
        D_0072D170 = 1;
    }
    return &D_0072D020;
}
