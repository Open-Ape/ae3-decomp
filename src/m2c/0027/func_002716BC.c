#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00371290(M2C_UNK *);                   /* extern */
M2C_UNK func_00428B80(void (*)());                  /* extern */
void func_00271D64();                               /* static */
extern s8 D_0073F808;
extern M2C_UNK D_0073F810;

M2C_UNK *func_002716BC(void) {
    if (D_0073F808 == 0) {
        func_00371290(&D_0073F810);
        D_0073F808 = 1;
        func_00428B80(func_00271D64);
    }
    return &D_0073F810;
}
