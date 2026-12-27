#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/GroundBehavior.h"

M2C_UNK Zenmai_showBody(void *, M2C_UNK);

/* When the ghost state begins, disables the puppet's shadow and hides the body associated with the windup key. */
s32 GroundBehavior_enterGhost(GroundBehavior *self) {
    void *temp_a0;

    temp_a0 = self->actor;
    M2C_FIELD(M2C_FIELD(temp_a0, void **, 0x14), s8 *, 0xAC) = 0;
    Zenmai_showBody(temp_a0 + 0x610, 0);
    return 0;
}
