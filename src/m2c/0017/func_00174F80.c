#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002782E0(s32);                         /* extern */

s32 func_00174F80(void *arg0) {
    void **temp_a0;
    void **temp_t7;

    temp_a0 = M2C_FIELD(arg0, void ***, 0x4B0);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x28)(temp_a0, arg0 + 0x4B0);
    temp_t7 = M2C_FIELD(arg0, void ***, 0x534);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, M2C_UNK (**)(void **, void *), 0x40)(temp_t7, arg0 + 0x534);
    }
    func_002782E0(M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x14));
    return 0;
}
