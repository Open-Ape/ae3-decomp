#include "common.h"
#include "m2c_macros.h"
#include "game/entity/PlatformEntity.h"

s32 MessagePipe_takeText(void *, M2C_UNK *);
extern M2C_UNK D_0071AD00;
extern M2C_UNK D_0071AD10;

/* Switches the touch shapes of the platform off or on when a message asks for it. */
void PlatformEntity_takeSensorMessages(PlatformEntity *self) {
    void *temp_s0;

    temp_s0 = &self->messages[0];
    if (MessagePipe_takeText(temp_s0, &D_0071AD00) != 0) {
        self->f5BC = 0;
    } else if (MessagePipe_takeText(temp_s0, &D_0071AD10) != 0) {
        self->f5BC = 1;
    }
}
