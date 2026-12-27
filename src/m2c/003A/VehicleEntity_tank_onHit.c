#include "common.h"

typedef struct { s128 a, b; } Name;

extern const Name D_0071FA40, D_0071FA60;
s32 VehicleEntity_recordHit(u8 *, s32, s32, u8 *);
s32 sound_play(const Name *);
f32 VehicleEntity_getHpFactor(void *);
void VehicleFlash_start(void *, s32, f32, f32);
void vibration_play(s32, s32, f32, f32);

s32 VehicleEntity_tank_onHit(u8 *self, s32 a, s32 b, u8 *info)
{
    Name key;
    s32 result = VehicleEntity_recordHit(self, a, b, info);
    if (result) {
        key = D_0071FA40;
        sound_play(&key);
        if (!self[0xA34])
            return 2;
        f32 delta = -*(f32 *)(info + 32);
        delta *= VehicleEntity_getHpFactor(self);
        f32 *value = (f32 *)(self + 0x60);
        *value += delta;
        if (value[1] < *value)
            *value = value[1];
        f32 scale = 1.0f;
        VehicleFlash_start(self + 0x754, 2, 0.4f, scale);
        key = D_0071FA60;
        vibration_play(0, (s32)&key, scale, scale);
    }
    return result != 0;
}
