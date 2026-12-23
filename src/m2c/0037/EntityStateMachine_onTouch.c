#include "common.h"
#include "m2c_macros.h"

void EntityStateMachine_onTouch(void **arg0, s32 key, s32 id, s128 pos) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(*arg0, void **, 0x14);
    if (M2C_FIELD(temp_t6, u8 *, 0xA) == 0) {
        M2C_FIELD(M2C_FIELD(temp_t6, void **, 0), void (**)(void *, s32, s32, s128), 0x24)(temp_t6, key, id, pos);
    }
}
