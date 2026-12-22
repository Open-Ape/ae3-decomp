#include "common.h"
#include "m2c_macros.h"

void **func_003216BC();                             /* extern */
extern s128 D_007121D0;

s32 func_00349E7C(void) {
    s32 (***temp_v0)(M2C_UNK);
    void **temp_v0_2;

    temp_v0_2 = func_003216BC();
    temp_v0 = M2C_FIELD(*temp_v0_2, s32 (***(**)(void **, s128))(M2C_UNK), 0x18)(temp_v0_2, D_007121D0);
    return (**temp_v0)(temp_v0) + 0x1EC;
}
