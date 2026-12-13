#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038D9CC(s32, M2C_UNK);                /* extern */
M2C_UNK func_0038DC78(s32, s32, M2C_UNK, f32);      /* extern */
s32 func_0038E4BC(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_0038EFC8(s32, f32);                    /* extern */
extern M2C_UNK D_006E4248;

void func_004E5B04(void *arg0) {
    f32 temp_f0;

    func_0038D9CC(M2C_FIELD(arg0, s32 *, 0), 8);
    func_0038EFC8(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, f32 *, 0xC));
    if (M2C_FIELD(arg0, u8 *, 0x10) != 0) {
        func_0038DC78(M2C_FIELD(arg0, s32 *, 0), func_0038E4BC(M2C_FIELD(arg0, s32 *, 0), &D_006E4248), 0, M2C_FIELD(arg0, f32 *, 0x14));
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x14) * 0.86f;
        M2C_FIELD(arg0, f32 *, 0x14) = temp_f0;
        if (temp_f0 <= 0.0f) {
            M2C_FIELD(arg0, f32 *, 0x14) = 0.0f;
        }
    }
}
