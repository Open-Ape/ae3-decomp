#include "common.h"
#include "m2c_macros.h"

void EntityStateMachine_interact(void **arg0) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(*arg0, void **, 0x14);
    if (M2C_FIELD(temp_t6, u8 *, 0xA) == 0) {
        M2C_FIELD(M2C_FIELD(temp_t6, void **, 0), void (**)(void *), 0x20)(temp_t6);
    }
}
