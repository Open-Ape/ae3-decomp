#include "common.h"
#include "m2c_macros.h"

s32 monkeyProcess_createHeld(s32);

void monkey_MonkeyPart_hold(void *arg0) {
    void **temp_t7;
    void *temp_s0;

    temp_t7 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void ***, 0x64);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    temp_s0 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_s0, s32 *, 0x64) = monkeyProcess_createHeld(M2C_FIELD(temp_s0, s32 *, 0x60));
}
