#include "common.h"
#include "m2c_macros.h"
#include "game/entity/PlatformEntity.h"

s32 MessagePipe_takeText(s32, M2C_UNK *);
extern M2C_UNK D_0071ACF0;
extern M2C_UNK D_0071ACF8;

/* Makes the platform solid or not when a message asks for it. */
void PlatformEntity_takeCollisionMessages(PlatformEntity *self) {
    s32 temp_s0;

    temp_s0 = &self->messages[0];
    if (MessagePipe_takeText(temp_s0, &D_0071ACF0) != 0) {
        self->f470 = 0;
    } else if (MessagePipe_takeText(temp_s0, &D_0071ACF8) != 0) {
        self->f470 = 1;
    }
}
