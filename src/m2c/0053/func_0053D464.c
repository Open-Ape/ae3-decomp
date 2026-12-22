#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002A7AF8();                  /* extern */
M2C_UNK func_002A7B3C();                  /* extern */
s32 func_002A7B6C();                      /* extern */
s32 func_002A7B78();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */

void func_0053D464(void *arg0) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_t7;

    if (M2C_FIELD(arg0, u8 *, 5) != 0) {
        temp_t7 = M2C_FIELD(arg0, M2C_UNK ***, 0x58);
        if (temp_t7 != NULL) {
            func_002A7B3C(temp_t7);
            if (func_002A7B6C(M2C_FIELD(arg0, M2C_UNK ***, 0x58)) != 0) {
                M2C_FIELD(arg0, void (**)(s32), 0x50)(func_002A7B78(M2C_FIELD(arg0, M2C_UNK ***, 0x58)));
                M2C_FIELD(arg0, u8 *, 5) = 0U;
            }
        }
    } else {
        temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x58);
        if (temp_s0 != NULL) {
            func_002A7AF8(temp_s0);
            func_0041A3B0(temp_s0);
            M2C_FIELD(arg0, M2C_UNK ***, 0x58) = NULL;
        }
    }
}
