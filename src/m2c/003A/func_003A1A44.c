#include "common.h"
#include "m2c_macros.h"

void **func_00221644();                             /* extern */
extern s128 D_0071FA20;

void func_003A1A44(void *arg0, s32 arg1) {
    void **temp_v0;
    void **temp_v0_2;

    if (M2C_FIELD(arg0, u8 *, 0xA34) == 0) {
        temp_v0 = func_00221644();
        if (M2C_FIELD(arg0, s32 *, 0xA38) == 1) {
            if (temp_v0 == arg1) {
                temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_0071FA20);
                M2C_FIELD(*temp_v0_2, M2C_UNK (**)(void **, M2C_UNK, void *), 0xC)(temp_v0_2, 1, arg0 + 0x990);
            }
        }
    }
}
