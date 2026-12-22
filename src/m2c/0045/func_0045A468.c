#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010B3D8();                      /* extern */
M2C_UNK func_0010B404();                      /* extern */
void **func_00221644();                             /* extern */
extern s128 D_006BBB10;

void func_0045A468(void *arg0) {
    s32 (***temp_a0)(M2C_UNK);
    s32 (***temp_v0_2)(M2C_UNK);
    void **temp_v0;

    temp_v0 = func_00221644();
    temp_v0_2 = M2C_FIELD(*temp_v0, s32 (***(**)(void **, s128))(M2C_UNK), 8)(temp_v0, D_006BBB10);
    temp_a0 = temp_v0_2;
    if (M2C_FIELD(arg0, u8 *, 0x134) == 1) {
        goto block_4;
    }
    if ((**temp_v0_2)(temp_a0) == 0x2B) {
        goto block_3;
    }
    goto block_7;
block_3:
block_4:
    M2C_FIELD(arg0, u8 *, 0x135) = 0U;
    func_0010B404(arg0 + 0x12C);
block_5:
block_6:
    M2C_FIELD(arg0, u8 *, 0x134) = 1U;
    return;
block_7:
    if (M2C_FIELD(arg0, u8 *, 0x135) != 0) {
        goto block_6;
    }
    func_0010B3D8(arg0 + 0x12C);
    M2C_FIELD(arg0, u8 *, 0x135) = 1U;
    goto block_5;
}
