#include "common.h"
#include "m2c_macros.h"

/* Notifies the optional completion listener, restores the puppet's placement setting and accepts completion. */
s32 enemy_FlyingAttack_tryComplete(void *arg0) {
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0xA1) = (u8) M2C_FIELD(arg0, u8 *, 0xC);
    return 1;
}
