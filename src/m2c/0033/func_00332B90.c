#include "common.h"
#include "m2c_macros.h"

s32 func_00246370();                                /* extern */
M2C_UNK func_002464B0(s32, s32, f32, f32);          /* extern */

void func_00332B90(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 8);
    func_002464B0(temp_s0, func_00246370(), 1.0f, 0.7f);
}
