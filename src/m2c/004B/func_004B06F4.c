#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8618;
extern M2C_UNK *D_0072D268;
extern s8 D_0072D290;

M2C_UNK **func_004B06F4(void) {
    if (D_0072D290 == 0) {
        D_0072D268 = &D_006A8618;
        D_0072D290 = 1;
    }
    return &D_0072D268;
}
