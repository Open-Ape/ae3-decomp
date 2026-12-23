#include "common.h"
#include "m2c_macros.h"

s32 func_0017C39C(s32, s32);
M2C_UNK EntityHandle_assign(s32, s32);
s32 getPlayer();

void func_004A17C0(void *arg0) {
    s32 temp_s0;

    if (func_0017C39C(M2C_FIELD(arg0, s32 *, 8), 7) == 0) {
        return;
    }
    temp_s0 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 8);
    EntityHandle_assign(temp_s0 + 0x168, getPlayer());
}
