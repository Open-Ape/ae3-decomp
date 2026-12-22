#include "common.h"
#include "m2c_macros.h"

void func_0010A71C(void *);                      /* extern */
M2C_UNK **(***func_0015DCDC(s32, s32))(M2C_UNK);    /* extern */
extern f32 D_00635488;

void func_0010A438(void *arg0) {
    f32 temp_f0;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x1C) - D_00635488;
    M2C_FIELD(arg0, f32 *, 0x1C) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x1C) = 0.0f;
        M2C_FIELD(arg0, f32 *, 0x10) = 0.0f;
    }
    func_0010A71C(arg0);
}
