#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00371290(M2C_UNK *);                   /* extern */
M2C_UNK func_00428B80(void (*)());                  /* extern */
void func_00271D48();                               /* static */
extern s8 D_0073F7F8;
extern M2C_UNK D_0073F800;

M2C_UNK *func_00271668(void) {
    if (D_0073F7F8 == 0) {
        func_00371290(&D_0073F800);
        D_0073F7F8 = 1;
        func_00428B80(func_00271D48);
    }
    return &D_0073F800;
}
