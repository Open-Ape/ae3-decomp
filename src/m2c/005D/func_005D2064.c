#include "common.h"
#include "m2c_macros.h"

void **func_0020B150();           /* extern */
extern s128 D_007176B0;

s32 func_005D2064(void *arg0) {
    M2C_UNK (***temp_v0_2)(M2C_UNK, u8);
    void **temp_v0;
    void *var_s0;

    var_s0 = arg0;
    if (M2C_FIELD(var_s0, s32 *, 0x78) == 0) {
        temp_v0 = func_0020B150(arg0 + 0x50);
        temp_v0_2 = M2C_FIELD(*temp_v0, M2C_UNK (***(**)(void **, s128))(M2C_UNK, u8), 8)(temp_v0, D_007176B0);
        (*(void (**)(void *, u8))*temp_v0_2)(temp_v0_2, M2C_FIELD(var_s0, u8 *, 0x70));
    }
    return M2C_FIELD(var_s0, s32 *, 0x78)++ >= M2C_FIELD(var_s0, s32 *, 0x74);
}
