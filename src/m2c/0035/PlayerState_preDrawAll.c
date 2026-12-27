#include "common.h"
#include "m2c_macros.h"

void PlayerState_preDrawAll(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x24);
    if (temp_t7 != NULL) {
        PlayerState_preDrawAll(temp_t7);
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 8)(arg0);
}
