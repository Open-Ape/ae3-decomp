#include "common.h"
#include "m2c_macros.h"

M2C_UNK **(***func_0015DCDC(s32, s32))(M2C_UNK);
M2C_UNK func_0038C098();

void boss_Cutin_draw(void *arg0) {
    if (M2C_FIELD(arg0, f32 *, 0x60) == 0.0f) {
        if (M2C_FIELD(arg0, u8 *, 0x66) == 1) {
            func_0038C098(M2C_FIELD(arg0, s32 *, 0x5C));
        }
    }
}
