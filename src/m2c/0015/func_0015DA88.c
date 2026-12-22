#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015DA80(M2C_UNK *);                   /* extern */
extern s8 D_007312C8;
extern M2C_UNK D_007312D0;

M2C_UNK *func_0015DA88(void) {
    if (D_007312C8 == 0) {
        func_0015DA80(&D_007312D0);
        D_007312C8 = 1;
    }
    return &D_007312D0;
}
