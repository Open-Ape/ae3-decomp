#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00428B80(void (*)());                  /* extern */
void func_00267800();                               /* static */
extern M2C_UNK D_006AF5D0;
extern s8 D_0073F7E0;
extern M2C_UNK *D_0073F7E8;

M2C_UNK **func_00267608(void) {
    if (D_0073F7E0 == 0) {
        D_0073F7E8 = &D_006AF5D0;
        D_0073F7E0 = 1;
        func_00428B80(func_00267800);
    }
    return &D_0073F7E8;
}
