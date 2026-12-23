#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA5F8;
extern s8 D_0072CCF0;
extern M2C_UNK *D_0072D130;

M2C_UNK **func_004BEB28(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CCF0 == 0) {
        D_0072D130 = &D_006AA5F8;
        D_0072CCF0 = 1;
    }
    return &D_0072D130;
}
