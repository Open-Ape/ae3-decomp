#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00428B80(void (*)());                  /* extern */
void func_0020C258();                               /* static */
extern M2C_UNK D_006ADDC8;
extern s8 D_0073B478;
extern M2C_UNK *D_0073B480;

M2C_UNK **func_0020B704(void) {
    if (D_0073B478 == 0) {
        D_0073B480 = &D_006ADDC8;
        D_0073B478 = 1;
        func_00428B80(func_0020C258);
    }
    return &D_0073B480;
}
