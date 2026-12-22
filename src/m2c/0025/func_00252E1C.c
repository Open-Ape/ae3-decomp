#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00252748(void **);                     /* extern */
extern s8 D_0073F260;
extern void *D_0073F268;

void **func_00252E1C(void) {
    if (D_0073F260 == 0) {
        func_00252748(&D_0073F268);
        D_0073F260 = 1;
    }
    return &D_0073F268;
}
