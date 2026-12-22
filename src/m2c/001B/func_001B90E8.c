#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017D074();                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

s32 func_001B90E8(void *arg0, void *arg1) {
    void **temp_a0;
    void **temp_a0_2;

    temp_a0 = M2C_FIELD(arg1, void ***, 4);
    M2C_FIELD(*temp_a0, s32 (**)(void **, void *, s32), 0x1C)(temp_a0, arg1, M2C_FIELD(arg1, s32 *, 0));
    temp_a0_2 = M2C_FIELD(arg0, void ***, 0x398);
    M2C_FIELD(*temp_a0_2, s32 (**)(void **, void *), 0x40)(temp_a0_2, (u8 *)arg0 + 0x398);
    M2C_FIELD(arg0, f32 *, 0x520) = (f32) M2C_FIELD(arg0, f32 *, 0x4AC);
    func_0017D074((u8 *)arg0 + 0x4D0);
    return 0;
}
