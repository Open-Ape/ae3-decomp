#include "common.h"
#include "m2c_macros.h"

s32 func_002460BC();                                /* extern */
M2C_UNK func_002464B0(void *, s32, f32, f32);       /* extern */

void func_00478438(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x58) == 8) {
        if ((M2C_FIELD(arg0, f32 *, 0x2024) / M2C_FIELD(arg0, f32 *, 0x202C)) <= 0.0f) {
            return;
        }
        /* Duplicate return node #4. Try simplifying control flow for better match */
        func_002464B0(arg0 + 0x20E0, func_002460BC(), 1.0f, 1.0f);
        return;
    }
    func_002464B0(arg0 + 0x20E0, func_002460BC(), 1.0f, 1.0f);
}
