#include "common.h"
#include "m2c_macros.h"

extern s128 D_007196C0;
extern s128 D_007196D0;

void MatTriggerEntity_onTouch(void *arg0, void **arg1) {
    s32 temp_t5;
    void **temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x118) >= 3) {
        if (M2C_FIELD(arg0, u8 *, 0x1FC) != 0) {
            temp_v0 = M2C_FIELD(*arg1, void **(**)(void **, s128), 8)(arg1, D_007196C0);
            if (temp_v0 != NULL) {
                if (M2C_FIELD(*temp_v0, s32 *, 0x58) == 0) {
                    goto block_4;
                }
            }
        } else {
block_4:
            if (M2C_FIELD(*arg1, s32 (**)(void **, s128), 8)(arg1, D_007196D0) == 0) {
                temp_t5 = M2C_FIELD(arg0, s32 *, 0x1F0) + 1;
                M2C_FIELD(arg0, s32 *, 0x1F0) = temp_t5;
                if (M2C_FIELD(arg0, u8 *, 0x114) != 0) {
                    if (temp_t5 == 1) {
                        M2C_FIELD(arg0, s8 *, 0x108) = (s8) temp_t5;
                    }
                } else {
                    M2C_FIELD(arg0, s8 *, 0x108) = 1;
                }
            }
        }
    }
}
