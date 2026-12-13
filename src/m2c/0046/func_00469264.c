#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_0010EFE0(s32, M2C_UNK *);              /* extern */
M2C_UNK func_00277118(s32, M2C_UNK, f32);           /* extern */
extern M2C_UNK D_006BD298;

void func_00469264(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x58) != 1) {
        func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006BD298);
        func_00277118(M2C_FIELD(arg0, s32 *, 0xE0), 0, 0.2f);
        func_001043E8(arg0, 1, 1);
    }
}
