#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00428B80(void (*)());                  /* extern */
void func_00168E34();                               /* static */
extern M2C_UNK D_006A5F90;
extern s8 D_00731428;
extern M2C_UNK *D_00731430;

M2C_UNK **func_001683DC(void) {
    if (D_00731428 == 0) {
        D_00731430 = &D_006A5F90;
        D_00731428 = 1;
        func_00428B80(func_00168E34);
    }
    return &D_00731430;
}
