#include "common.h"
#include "m2c_macros.h"

s32 func_002460BC();                                /* extern */
M2C_UNK func_002464B0(s32, s32, f32, f32);          /* extern */

void func_003105C4(s32 *arg0) {
    s32 temp_s0;

    temp_s0 = *arg0;
#ifdef VERSION_SCPS_15096
    func_002464B0(temp_s0 + 0xE0, func_002460BC(), 1.0f, 1.0f);
#else
    func_002464B0(temp_s0 + 0xF0, func_002460BC(), 1.0f, 1.0f);
#endif
}
