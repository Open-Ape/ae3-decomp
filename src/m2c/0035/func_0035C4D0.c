#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK func_003C7D78();                     /* extern */
M2C_UNK func_003C8D28();                    /* extern */
M2C_UNK func_003FC658();                         /* extern */
s32 func_00403808();                             /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
extern s32 D_00697D44;

void func_0035C4D0(M2C_UNK **arg0, s32 arg1) {
    s32 temp_t6;
    s32 temp_v0;
    u8 temp_s1;

    temp_s1 = arg1 & 0xFF;
    temp_v0 = DIntr();
    M2C_FIELD(arg0, s8 *, 0xC4) = 1;
    if (M2C_FIELD(arg0, u8 *, 0xC) != 0) {
        goto block_7;
    }
    if (func_00403808(M2C_FIELD(arg0, s32 *, 0x68)) == 0) {
        goto block_3;
    }
    func_003FC658(M2C_FIELD(arg0, s32 *, 0x68));
    D_00697D44 -= 1;
block_3:
    if (temp_v0 == 0) {
        goto block_6;
    }
    func_0043FBF0();
    return;
block_6:
    return;
block_7:
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x88);
    if (temp_t6 != 0) {
        goto block_9;
    }
    M2C_FIELD(arg0, s8 *, 0x78) = 1;
    M2C_FIELD(arg0, u8 *, 0x79) = temp_s1;
    func_003C8D28(M2C_FIELD(arg0, s32 *, 0x6C), 0);
    goto block_3;
block_9:
    if (temp_t6 != 1) {
        goto block_3;
    }
    func_003C7D78(M2C_FIELD(arg0, s32 *, 0x6C), temp_s1);
    goto block_3;
}
