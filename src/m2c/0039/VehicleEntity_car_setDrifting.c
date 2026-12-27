#include "common.h"
#include "game/vehicles/VehicleEntity_car.h"

void VehicleSound_play(void *);

/* Switches sliding round a curve on or off; the squealing of the brakes begins when it starts. */
void VehicleEntity_car_setDrifting(VehicleEntity_car *self, s32 arg1) {
    u8 v = arg1;
    s32 cur = *(u8 *)&self->brake;
    if ((cur | (v ^ 1)) == 0) {
        VehicleSound_play(self->sound);
    }
    *(u8 *)&self->brake = v;
}
