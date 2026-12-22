#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036F380(M2C_UNK *);                   /* extern */
f32 func_0036F4D4(M2C_UNK *);                   /* extern */
extern s8 D_00731438;
extern M2C_UNK D_00731440;

f32 func_00168DAC(void) {
    if (D_00731438 == 0) {
        func_0036F380(&D_00731440);
        D_00731438 = 1;
    }
    return func_0036F4D4(&D_00731440);
}
