#include "common.h"
#include "m2c_macros.h"
#include "game/entity/RangeCameraEntity.h"

s32 MessagePipe_takeText(s32, M2C_UNK *);
extern M2C_UNK D_0071AF60;
extern M2C_UNK D_0071AF68;

/* Lets other objects switch the range camera on or off by message; called in every update. */
void RangeCameraEntity_takeSwitchMessages(RangeCameraEntity *self) {
    s32 temp_s0;

    temp_s0 = &self->messages[0];
    if (MessagePipe_takeText(temp_s0, &D_0071AF60) != 0) {
        self->enabled = 1;
    } else if (MessagePipe_takeText(temp_s0, &D_0071AF68) != 0) {
        self->enabled = 0;
    }
}
