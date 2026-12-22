#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003786B0();                     /* extern */
extern f32 D_00635488;

void func_00378728(void **arg0) {
    void **temp_a0_2;
    void **temp_t7;
    void *temp_a0;
    void *temp_t6;

    temp_a0 = M2C_FIELD(*arg0, void **, 0x14);
    if (M2C_FIELD(temp_a0, u8 *, 0xA) == 0) {
        M2C_FIELD(temp_a0, s32 *, 0xC) = (s32) (M2C_FIELD(temp_a0, s32 *, 0xC) + 1);
        M2C_FIELD(temp_a0, f32 *, 0x10) = (f32) (M2C_FIELD(temp_a0, f32 *, 0x10) + D_00635488);
        if (M2C_FIELD(temp_a0, u8 *, 8) == 0) {
            M2C_FIELD(M2C_FIELD(temp_a0, void **, 0), void (**)(void *), 0x14)(temp_a0);
            M2C_FIELD(M2C_FIELD(*arg0, void ***, 0x14), s8 *, 8) = 1;
        }
        temp_a0_2 = M2C_FIELD(*arg0, void ***, 0x14);
        M2C_FIELD(*temp_a0_2, void (**)(void **), 0x10)(temp_a0_2);
        temp_t6 = *arg0;
        if (M2C_FIELD(temp_t6, u8 *, 4) != 0) {
            temp_t7 = M2C_FIELD(temp_t6, void ***, 0x14);
            M2C_FIELD(*temp_t7, void (**)(void **), 0x1C)(temp_t7);
        }
    }
    func_003786B0(arg0);
}
