#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004D6118(M2C_UNK *);                   /* extern */
extern s8 D_0072D3C8;
extern M2C_UNK D_00772030;

M2C_UNK *func_004D60D0(void) {
    if (D_0072D3C8 == 0) {
        func_004D6118(&D_00772030);
        D_0072D3C8 = 1;
    }
    return &D_00772030;
}
