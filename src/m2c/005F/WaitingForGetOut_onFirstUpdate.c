#include "common.h"
#include "m2c_macros.h"
#include "game/objects/WaitingForGetOut.h"

void cameras_changeByName(void *, M2C_UNK, f32);
void **getPlayer();
f32 rangeCamera_getBlendTime(f32);

void WaitingForGetOut_onFirstUpdate(WaitingForGetOut *self) {
    cameras_changeByName(self->owner + 0x80, 0, rangeCamera_getBlendTime(M2C_FIELD(self->owner, f32 *, 0xF34)));
    self->origin = (s128) M2C_FIELD(getPlayer(), s128 *, 0x30);
}
