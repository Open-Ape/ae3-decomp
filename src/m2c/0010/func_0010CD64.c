#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010CD14();                      /* extern */
M2C_UNK **(***func_0015DCDC(s32, s32))(M2C_UNK);    /* extern */

void func_0010CD64(void *arg0, f32 fparg0) {
    if (fparg0 == 0.0f) {
        func_0010CD14(arg0);
        return;
    }
    M2C_FIELD(arg0, f32 *, 0x28) = fparg0;
    M2C_FIELD(arg0, s32 *, 0x34) = -1;
}
