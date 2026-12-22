#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00428B80(void (*)());                  /* extern */
void func_0029D8C0();                               /* static */
extern M2C_UNK D_006B0218;
extern s8 D_0073FE50;
extern M2C_UNK *D_0073FE58;

M2C_UNK **func_0029D7F4(void) {
    if (D_0073FE50 == 0) {
        D_0073FE58 = &D_006B0218;
        D_0073FE50 = 1;
        func_00428B80(func_0029D8C0);
    }
    return &D_0073FE58;
}
