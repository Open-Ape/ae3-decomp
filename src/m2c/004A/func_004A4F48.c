#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A76C0;
extern M2C_UNK *D_0072CB28;
extern s8 D_0072CB78;

M2C_UNK **func_004A4F48(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CB78 == 0) {
        D_0072CB28 = &D_006A76C0;
        D_0072CB78 = 1;
    }
    return &D_0072CB28;
}
