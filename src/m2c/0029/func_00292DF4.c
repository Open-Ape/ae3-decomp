#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00428B80(void (*)());                  /* extern */
void func_00292EB0();                               /* static */
extern M2C_UNK D_006AFC18;
extern s8 D_0073FDE8;
extern M2C_UNK *D_0073FDF0;

M2C_UNK **func_00292DF4(void) {
    if (D_0073FDE8 == 0) {
        D_0073FDF0 = &D_006AFC18;
        D_0073FDE8 = 1;
        func_00428B80(func_00292EB0);
    }
    return &D_0073FDF0;
}
