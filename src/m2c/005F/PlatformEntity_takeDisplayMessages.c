#include "common.h"
#include "m2c_macros.h"
#include "game/entity/PlatformEntity.h"

s32 MessagePipe_takeText(s32, M2C_UNK *);
extern M2C_UNK D_0071ACD8;
extern M2C_UNK D_0071ACE8;

/* Hides or shows the platform when a message asks for it. */
void PlatformEntity_takeDisplayMessages(PlatformEntity *self) {
    s32 temp_s0;

    temp_s0 = &self->messages[0];
    if (MessagePipe_takeText(temp_s0, &D_0071ACD8) != 0) {
        self->visible = 0;
    } else if (MessagePipe_takeText(temp_s0, &D_0071ACE8) != 0) {
        self->visible = 1;
    }
}
