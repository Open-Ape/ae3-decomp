#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/Elephant.h"

/* Lets the actions of sucking and throwing act on the target, once per frame. */
s32 Elephant_interactSuction(Elephant *self) {
    void **temp_a0;
    void **temp_a0_2;

    temp_a0 = self->link5A4;
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x38)(temp_a0, &self->link5A4);
    temp_a0_2 = self->link610;
    M2C_FIELD(*temp_a0_2, M2C_UNK (**)(void **, void *), 0x38)(temp_a0_2, &self->link610);
    return 0;
}
