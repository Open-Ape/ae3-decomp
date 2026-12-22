#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00428B80(void (*)());                  /* extern */
void func_00291E4C();                               /* static */
extern M2C_UNK D_006AFAF0;
extern s8 D_0073FD98;
extern M2C_UNK *D_0073FDA0;

M2C_UNK **func_00291DFC(void) {
    if (D_0073FD98 == 0) {
        D_0073FDA0 = &D_006AFAF0;
        D_0073FD98 = 1;
        func_00428B80(func_00291E4C);
    }
    return &D_0073FDA0;
}
