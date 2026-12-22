#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002565D8(M2C_UNK *);                   /* extern */
M2C_UNK func_00256620(M2C_UNK *);                   /* extern */
extern s8 D_0072C798;
extern M2C_UNK D_00771530;

void func_00123730(void) {
    if (D_0072C798 == 0) {
        func_002565D8(&D_00771530);
        D_0072C798 = 1;
    }
    func_00256620(&D_00771530);
}
