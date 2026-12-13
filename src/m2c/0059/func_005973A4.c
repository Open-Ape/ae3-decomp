#include "common.h"
#include "m2c_macros.h"

s32 func_0033F318(void *, M2C_UNK, M2C_UNK);        /* extern */
extern void *D_006971D8;

s32 func_005973A4(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x20);
    if (M2C_FIELD(M2C_FIELD(temp_a0, void **, 4), s32 *, 0x10) != 1) {
        return func_0033F318(temp_a0, 6, 1);
    }
    M2C_FIELD(M2C_FIELD(D_006971D8, void **, 0xC0), f32 *, 0x10) = 8.0f;
    M2C_FIELD(M2C_FIELD(D_006971D8, void **, 0xC4), f32 *, 0x10) = 8.0f;
    return 0;
}
