#include "common.h"
#include "game/vehicles/VehicleEntity_boat.h"

typedef struct {
    u128 a, b;
} Name;

s32 sound_playAt(Name *, u128, s32, s32, s32, s32, s32, f32);

/* Plays the sound of an oar at its place when the oar goes into the water or comes out of it. */
void VehicleEntity_boat_playOarSound(VehicleEntity_boat *self, u8 on, u128 color)
{
    Name copy = *(on ? (Name *)&self->on : (Name *)&self->off);
    sound_playAt(&copy, color, 0x40, 0x40, 0, 0, 0, 1.0f);
}
