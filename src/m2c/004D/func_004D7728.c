#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020C2D8(s32, s32);                    /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
s32 func_004D7780(void *);                          /* extern */

s32 func_004D7728(void *arg0) {
    s32 temp_s0;
    void **temp_a0;

    temp_a0 = M2C_FIELD(arg0, void ***, 0x14);
    if (!(M2C_FIELD(*temp_a0, s32 (**)(void **), 0xC)(temp_a0) & 0xFF)) {
        temp_s0 = M2C_FIELD(arg0, s32 *, 4);
        func_0020C2D8(temp_s0, func_004D7780(arg0));
    }
    return 0;
}
