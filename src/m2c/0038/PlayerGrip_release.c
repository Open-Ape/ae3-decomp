#include "common.h"
#include "m2c_macros.h"

/* Notes that the player has let go of the hanger or rope. */
void PlayerGrip_release(void *arg0) {
    void *temp_t7;

    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 4)(arg0);
    temp_t7 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_t7, s8 *, 0) = 0;
    M2C_FIELD(temp_t7, s8 *, 0x94) = 0;
}
