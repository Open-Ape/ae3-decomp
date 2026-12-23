#include "common.h"
#include "m2c_macros.h"

void EntityStateMachine_preDraw(void **arg0) {
    void **temp_a0_2;
    void *temp_a0;

    temp_a0 = M2C_FIELD(*arg0, void **, 0x14);
    if (M2C_FIELD(temp_a0, u8 *, 0xA) == 0) {
        if (M2C_FIELD(temp_a0, u8 *, 9) == 0) {
            M2C_FIELD(M2C_FIELD(temp_a0, void **, 0), void (**)(void *), 0xC)(temp_a0);
            M2C_FIELD(M2C_FIELD(*arg0, void ***, 0x14), s8 *, 9) = 1;
        }
        temp_a0_2 = M2C_FIELD(*arg0, void ***, 0x14);
        M2C_FIELD(*temp_a0_2, void (**)(void **), 8)(temp_a0_2);
    }
}
