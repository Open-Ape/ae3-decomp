#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/GroundBehavior.h"

M2C_UNK Puppet_update(s32);

/* Calls the motion update and any attached exit action before updating the departing enemy's puppet. */
s32 GroundBehavior_updateLeave(GroundBehavior *self) {
    void **temp_a0;
    void **temp_t7;

    temp_a0 = (void **)self->animation;
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x28)(temp_a0, &self->animation);
    temp_t7 = self->link534;
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, M2C_UNK (**)(void **, void *), 0x40)(temp_t7, &self->link534);
    }
    Puppet_update(M2C_FIELD(self->actor, s32 *, 0x14));
    return 0;
}
