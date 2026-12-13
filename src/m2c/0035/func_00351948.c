#include "common.h"
#include "m2c_macros.h"

void *func_00344D90(void *);
s32 func_0035188C(void *, f32);
M2C_UNK func_003519C8(void *);                      /* extern */

void func_00351948(void *arg0) {
    if (func_0035188C(arg0, M2C_FIELD(M2C_FIELD(M2C_FIELD(func_00344D90(M2C_FIELD(arg0, void **, 0x2C)), void **, 8), void **, 0x148), f32 *, 0x30)) != 0) {
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) & ~1);
        if (M2C_FIELD(arg0, s32 *, 0x3C) != 0) {
            func_003519C8(arg0);
        }
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 0x20)(arg0);
    } else {
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) | 1);
    }
}
