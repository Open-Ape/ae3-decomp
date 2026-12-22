#include "common.h"
#include "demo_disc.h"
#include "m2c_macros.h"

M2C_UNK func_0038D9CC(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_0038DAC8(M2C_UNK *, s32, M2C_UNK);     /* extern */
M2C_UNK func_0038EFC8(M2C_UNK *, f32);              /* extern */
extern s32 D_0073FF28;
extern s32 D_0073FF2C;

void func_0053EC64(void *arg0) {
    if (!isDemo()) {
        func_0038D9CC(M2C_FIELD(arg0, M2C_UNK **, 0), 8);
        func_0038EFC8(M2C_FIELD(arg0, M2C_UNK **, 0), M2C_FIELD(arg0, f32 *, 0xC));
        if (D_0073FF28 == 0) {
            func_0038DAC8(M2C_FIELD(arg0, M2C_UNK **, 0), M2C_FIELD(arg0, s32 *, 0x10), 0xC);
            func_0038DAC8(M2C_FIELD(arg0, M2C_UNK **, 0), M2C_FIELD(arg0, s32 *, 0x14), 0xC);
        }
        if (D_0073FF28 == D_0073FF2C) {
            func_0038DAC8(M2C_FIELD(arg0, M2C_UNK **, 0), M2C_FIELD(arg0, s32 *, 0x18), 0xC);
            func_0038DAC8(M2C_FIELD(arg0, M2C_UNK **, 0), M2C_FIELD(arg0, s32 *, 0x1C), 0xC);
        }
    }
}
