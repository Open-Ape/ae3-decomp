#include "common.h"
#include "m2c_macros.h"

/* Clears the model's sensor owner when the player is caught so the model stops submitting its sensors. */
void CatchTarget_Player_onStrike(void *arg0) {
    M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), void **, 0x2E4), void **, 4), s32 *, 0xC) = 0;
}
