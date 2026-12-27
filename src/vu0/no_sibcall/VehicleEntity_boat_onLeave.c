#include "common.h"
#include "game/vehicles/VehicleEntity_boat.h"

typedef float v4sf __attribute__((vector_size(16)));

void vehicle_playLeavingSounds(void *);
void vehicle_playRideSmoke(void *, u128);
void VehicleEntity_boat_stopOarTrails(void *);

void VehicleEntity_boat_onLeave(VehicleEntity_boat *self)
{
    v4sf t, r, p;
    vehicle_playLeavingSounds(self);
    p = *(v4sf *)&self->pos;
    t = __builtin_mips5900_vmulbc(15, ((v4sf *)&self->world)[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, ((v4sf *)&self->world)[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, ((v4sf *)&self->world)[2], p, 4, t);
    r = __builtin_mips5900_vmaddbc(15, t, ((v4sf *)&self->world)[3], p, 8, r);
    vehicle_playRideSmoke(self, (u128)r);
    self->active = 0;
    VehicleEntity_boat_stopOarTrails(self);
}
