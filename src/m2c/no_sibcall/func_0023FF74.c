#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023FFB4();                            /* extern */
M2C_UNK func_00253F20(s32);                         /* extern */
M2C_UNK func_00485C84(s32, s32);                    /* extern */

void func_0023FF74(void *arg0) {
    s32 temp_a0;

    func_0023FFB4(arg0);
    func_00253F20(arg0 + 0xC);
    temp_a0 = M2C_FIELD(arg0, s32 *, 0);
    func_00485C84(temp_a0, (s32) (M2C_FIELD(arg0, s32 *, 8) - temp_a0) >> 2);
}
