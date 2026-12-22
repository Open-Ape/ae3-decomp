#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002782D0(s32);                         /* extern */

s32 func_001A4CBC(void *arg0) {
    void **temp_a0;

    func_002782D0(M2C_FIELD(arg0, s32 *, 0x10));
    temp_a0 = M2C_FIELD(arg0, void ***, 0x8E0);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x40)(temp_a0, arg0 + 0x8E0);
    return 0;
}
