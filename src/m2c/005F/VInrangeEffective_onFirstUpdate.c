#include "common.h"
#include "m2c_macros.h"
#include "game/objects/VInrangeEffective.h"
void cameras_changeByName(void *, M2C_UNK, f32);
int getPlayer();
f32 rangeCamera_getBlendTime(f32);

/* Remembers where the player stands, blends to the camera of the range and switches its trigger on. */
void VInrangeEffective_onFirstUpdate(VInrangeEffective *self) {
    void **temp_v0;
    void *temp_a0;
    void *temp_t6;

    temp_v0 = (void **)getPlayer();
    temp_t6 = self->owner;
    self->unknown_50 = (s128) M2C_FIELD(temp_v0, s128 *, 0x30);
    M2C_FIELD(temp_t6, s128 *, 0x10F0) = (s128) M2C_FIELD(temp_v0, s128 *, 0x30);
    cameras_changeByName(self->owner + 0x80, 0, rangeCamera_getBlendTime(M2C_FIELD(temp_t6, f32 *, 0xF34)));
    temp_a0 = self->owner;
    (*M2C_FIELD(temp_a0, void (***)(void *, M2C_UNK), 0xF74))(temp_a0 + 0xF74, 1);
}
