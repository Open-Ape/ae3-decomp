#include "common.h"
void VehicleFlash_start(void *, s32, f32, f32);

/* Lets a damaged vehicle glow red below 80 % of its health, faster and stronger below 50 % and 30 %; called every frame. */
void VehicleEntity_updateDamageFlash(u8 *self)
{
    u8 *copy = self;
    f32 threshold = 0.3f;

    f32 ratio = *(f32 *)(self + 0x60) / *(f32 *)(self + 0x64);
    if (ratio < threshold) {
        VehicleFlash_start(self + 0x754, 1, 0.4f, 0.4f);
    } else if (ratio < 0.5f) {
        VehicleFlash_start(copy + 0x754, 1, 0.3f, 0.8f);
    } else if (ratio < 0.8f) {
        VehicleFlash_start(copy + 0x754, 1, 0.2f, 1.5f);
    }
}
