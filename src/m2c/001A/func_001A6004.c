#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002782E0();                         /* extern */

s32 func_001A6004(void *arg0, void *arg1) {
    void **temp_a0;
    void **temp_a0_2;
    void **temp_a0_3;
    void **temp_a0_4;

    temp_a0 = M2C_FIELD(arg1, void ***, 4);
    M2C_FIELD(*temp_a0, s32 (**)(void **, void *, s32), 0x1C)(temp_a0, arg1, M2C_FIELD(arg1, s32 *, 0));
    temp_a0_2 = M2C_FIELD(arg0, void ***, 0x350);
    M2C_FIELD(*temp_a0_2, s32 (**)(void **, void *), 0x40)(temp_a0_2, arg0 + 0x350);
    temp_a0_3 = M2C_FIELD(arg0, void ***, 0x380);
    M2C_FIELD(*temp_a0_3, s32 (**)(void **, void *), 0x40)(temp_a0_3, arg0 + 0x380);
    temp_a0_4 = M2C_FIELD(arg0, void ***, 0x3AC);
    M2C_FIELD(*temp_a0_4, s32 (**)(void **, void *), 0x40)(temp_a0_4, arg0 + 0x3AC);
    func_002782E0(M2C_FIELD(arg0, s32 *, 0xC));
    return 0;
}
