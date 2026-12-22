#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
M2C_UNK func_00428B80(void (*)());                  /* extern */
void func_0031AC68();                               /* static */
extern M2C_UNK D_006B1930;
extern s8 D_00741928;
extern M2C_UNK *D_00741930;

M2C_UNK **func_0031A988(void) {
    if (D_00741928 == 0) {
        D_00741930 = &D_006B1930;
        D_00741928 = 1;
        func_00428B80(func_0031AC68);
    }
    return &D_00741930;
}
