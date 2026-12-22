#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00428B80(void (*)());                  /* extern */
void func_0020C274();                               /* static */
extern M2C_UNK D_006ADDA0;
extern s8 D_0073B488;
extern M2C_UNK *D_0073B490;

M2C_UNK **func_0020C14C(void) {
    if (D_0073B488 == 0) {
        D_0073B490 = &D_006ADDA0;
        D_0073B488 = 1;
        func_00428B80(func_0020C274);
    }
    return &D_0073B490;
}
