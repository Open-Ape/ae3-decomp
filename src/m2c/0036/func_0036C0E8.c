#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001DDB60(s32);                         /* extern */
M2C_UNK func_001F0268(s32);                         /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
s32 func_003704E8(s32);                             /* extern */
M2C_UNK func_00402F70(s32);                         /* extern */
M2C_UNK func_0041A3B0(s32);                         /* extern */

void func_0036C0E8(void *arg0) {
    s32 temp_s0;

    if (M2C_FIELD(arg0, s32 *, 0x14) != 0) {
        func_00402F70(M2C_FIELD(arg0, s32 *, 0x18));
        temp_s0 = M2C_FIELD(arg0, s32 *, 0x14);
        if (temp_s0 != 0) {
            func_001DDB60(temp_s0);
            func_0041A3B0(temp_s0);
        }
        M2C_FIELD(arg0, s32 *, 0x14) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x28) != 0) {
        func_00402F70(M2C_FIELD(arg0, s32 *, 0x18));
        if (M2C_FIELD(arg0, u8 *, 0x2C) == 0) {
            func_0036EDE8(M2C_FIELD(arg0, s32 *, 0x28));
            M2C_FIELD(arg0, s32 *, 0x28) = 0;
        }
    }
    func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x24)));
}
