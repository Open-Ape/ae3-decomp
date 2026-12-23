#include "common.h"
#include "m2c_macros.h"

void **getPlayer();
extern s128 D_0071F2C0;
extern M2C_UNK (*D_0072C690)(u8, s32, u8);

void VehicleEntity_006B7328_onTouch(void *arg0, s32 arg1) {
    void **temp_v0;
    void **temp_v0_2;

    if (M2C_FIELD(arg0, u8 *, 0x8D4) == 0) {
        temp_v0 = getPlayer();
        if (temp_v0 == arg1) {
            temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_0071F2C0);
            M2C_FIELD(*temp_v0_2, M2C_UNK (**)(void **, M2C_UNK, void *), 0xC)(temp_v0_2, 1, arg0 + 0x920);
        }
    }
}
