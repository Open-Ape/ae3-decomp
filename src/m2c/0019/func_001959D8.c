#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002782E0(s32);                         /* extern */

s32 func_001959D8(void *arg0) {
    void **temp_a0;
    void **temp_a0_2;

    temp_a0 = M2C_FIELD(arg0, void ***, 0x4C0);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x40)(temp_a0, arg0 + 0x4C0);
    temp_a0_2 = M2C_FIELD(arg0, void ***, 0x490);
    M2C_FIELD(*temp_a0_2, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_2, arg0 + 0x490);
    func_002782E0(M2C_FIELD(arg0, s32 *, 0x14));
    return 0;
}
