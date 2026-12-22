#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00371290(M2C_UNK *);                   /* extern */
M2C_UNK func_00428B80(void (*)());                  /* extern */
void func_00271D80();                               /* static */
extern s8 D_0073F818;
extern M2C_UNK D_0073F820;

M2C_UNK *func_00271710(void) {
    if (D_0073F818 == 0) {
        func_00371290(&D_0073F820);
        D_0073F818 = 1;
        func_00428B80(func_00271D80);
    }
    return &D_0073F820;
}
