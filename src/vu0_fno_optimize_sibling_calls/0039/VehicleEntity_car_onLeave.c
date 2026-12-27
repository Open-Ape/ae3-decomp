/* matching device: -mvu0-use-vf1-vf31 for the transform and
 * -fno-optimize-sibling-calls to retain the common return path. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"
#include "game/vehicles/VehicleEntity_car.h"

typedef float Vec __attribute__((vector_size(16)));

s32 EffectHandle_isAlive(void *);
void EffectHandle_stop(u16 *, s32);
void cameras_change(void **, s32, f32);
void spriteLayers_delete(s32);
void LayoutSet_clear(void *);
s32 playerCamera_find(void);
void VehicleEntity_car_stopEngineSounds(s32);
void VehicleSound_play(void *);
void vehicle_playLeavingSounds(void *);
void vehicle_playRideSmoke(s32, s128);
f32 Vector_dot(s128, s128);
extern s128 D_0071E950;

static inline s128 clearY(s128 value)
{
    s128 low;
    /* matching device: pair X with floating-point zero before restoring Z and W. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(0.0f), "r"(value));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(value, value), low);
}

/* The four aligned columns are weighted by the corresponding input lanes. */
static inline s128 transform(void *self, s128 vector)
{
    Vec v = (Vec)vector;
    Vec x = (Vec)M2C_FIELD(self, s128 *, 0x930);
    Vec y = (Vec)M2C_FIELD(self, s128 *, 0x940);
    Vec z = (Vec)M2C_FIELD(self, s128 *, 0x950);
    Vec w = (Vec)M2C_FIELD(self, s128 *, 0x960);
    Vec acc = __builtin_mips5900_vmulbc(15, x, v, 1, x);
    acc = __builtin_mips5900_vmaddbc(15, acc, y, v, 2, y);
    acc = __builtin_mips5900_vmaddbc(15, acc, z, v, 4, z);
    return (s128)__builtin_mips5900_vmaddbc(15, acc, w, v, 8, w);
}

void VehicleEntity_car_onLeave(VehicleEntity_car *self)
{
    void **manager;
    void **item;
    void *first, *second;
    s128 v;

    self->player = 0;
    self->unknown_A28 = 1;
    self->amount = 1.0f;
    manager = (void **)playerCamera_find();
    if (manager) {
        item = M2C_FIELD(*manager, void **(**)(void **, s128), 0x18)(manager, D_0071E950);
        if (item)
            M2C_FIELD(*item, void (**)(void **), 0x18)(item);
        cameras_change(manager, 0, 2.0f);
    }

    if (self->life > 0.0f && self->contact) {
        s128 horizontal = clearY(self->velocity);
        if (__builtin_sqrtf(Vector_dot(horizontal, horizontal)) * 0.35999995f > 30.0f)
            VehicleSound_play(self->sound);
    }

    v = self->exhaustOffset;
    first = self->lamps;
    vehicle_playRideSmoke((s32)self, transform(self, v));
    vehicle_playLeavingSounds(self);
    VehicleEntity_car_stopEngineSounds((s32)self);
    LayoutSet_clear(&self->page);
    spriteLayers_delete(0x18);
    if (EffectHandle_isAlive(first))
        EffectHandle_stop(first, 3);
    second = &self->lamps[4];
    if (EffectHandle_isAlive(second))
        EffectHandle_stop(second, 3);
}
