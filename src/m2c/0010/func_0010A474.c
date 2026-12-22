#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010A71C();                      /* extern */
M2C_UNK **(***func_0015DCDC(s32, s32))(M2C_UNK);    /* extern */
extern f32 D_00635488;

void func_0010A474(void *arg0, void **arg1) {
    f32 temp_f0;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x1C) - D_00635488;
    M2C_FIELD(arg0, f32 *, 0x1C) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x1C) = 0.0f;
        M2C_FIELD(arg0, f32 *, 0x10) = 0.0f;
    }
    if (M2C_FIELD(arg0, u8 *, 4) != 0) {
        M2C_FIELD(*arg1, void (**)(void **, f32), 4)(arg1, M2C_FIELD(arg0, f32 *, 0x14));
    }
    if (M2C_FIELD(arg0, u8 *, 6) != 0) {
        M2C_FIELD(*arg1, void (**)(void **), 0)(arg1);
    }
    if (M2C_FIELD(arg0, u8 *, 5) != 0) {
        M2C_FIELD(*arg1, void (**)(void **), 8)(arg1);
    }
    if (M2C_FIELD(arg0, u8 *, 7) != 0) {
        M2C_FIELD(*arg1, void (**)(void **), 0x10)(arg1);
    }
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        M2C_FIELD(*arg1, void (**)(void **), 0x18)(arg1);
    }
    if (M2C_FIELD(arg0, u8 *, 9) != 0) {
        M2C_FIELD(*arg1, void (**)(void **), 0xC)(arg1);
    }
    if (M2C_FIELD(arg0, u8 *, 0xA) != 0) {
        M2C_FIELD(*arg1, void (**)(void **), 0x14)(arg1);
    }
    func_0010A71C(arg0);
}
