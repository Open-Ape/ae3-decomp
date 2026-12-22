#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00428B80(void (*)());                  /* extern */
void func_002EB38C();                               /* static */
extern M2C_UNK D_006B0880;
extern s8 D_00741820;
extern M2C_UNK *D_00741828;

M2C_UNK **func_002EB200(void) {
    if (D_00741820 == 0) {
        D_00741828 = &D_006B0880;
        D_00741820 = 1;
        func_00428B80(func_002EB38C);
    }
    return &D_00741828;
}
