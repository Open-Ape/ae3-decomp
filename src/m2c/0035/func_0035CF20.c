#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_0036EDE8();                       /* extern */
s32 func_003704E8();                       /* extern */
s32 func_0037052C();                       /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_005B62E0();                  /* extern */

void func_0035CF20(void *arg0) {
    M2C_UNK **temp_a0;
    M2C_UNK **temp_s0;
    s32 *temp_a0_2;

    temp_a0 = M2C_FIELD(arg0, M2C_UNK ***, 0x14);
    if (temp_a0 != NULL) {
        if (func_0037052C(*temp_a0) & 0xFF) {
            func_001F0268(func_003704E8(M2C_FIELD(M2C_FIELD(arg0, M2C_UNK ***, 0x14), M2C_UNK **, 0)));
        }
        temp_a0_2 = M2C_FIELD(M2C_FIELD(arg0, M2C_UNK ***, 0x14), s32 **, 0x20);
        if ((temp_a0_2 != NULL) && (M2C_FIELD(arg0, u8 *, 0x18) == 0)) {
            func_0036EDE8(temp_a0_2);
            M2C_FIELD(M2C_FIELD(arg0, M2C_UNK ***, 0x14), s32 *, 0x20) = 0;
        }
        temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x14);
        if (temp_s0 != NULL) {
            func_005B62E0(temp_s0);
            func_0041A3B0(temp_s0);
        }
        M2C_FIELD(arg0, M2C_UNK ***, 0x14) = NULL;
    }
}
