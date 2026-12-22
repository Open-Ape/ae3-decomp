#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00428B80(void (*)());                  /* extern */
void func_002A1A8C();                               /* static */
extern M2C_UNK D_006B0240;
extern s8 D_0073FED0;
extern M2C_UNK *D_0073FED8;

M2C_UNK **func_002A19C0(void) {
    if (D_0073FED0 == 0) {
        D_0073FED8 = &D_006B0240;
        D_0073FED0 = 1;
        func_00428B80(func_002A1A8C);
    }
    return &D_0073FED8;
}
