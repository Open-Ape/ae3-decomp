#include "common.h"

void VehicleSound_stop(void *arg0);

/* Ends both sounds of the engine when the player leaves the car. */
void VehicleEntity_car_stopEngineSounds(s32 arg0) {
    VehicleSound_stop(arg0 + 0xD30);
    VehicleSound_stop(arg0 + 0xD60);
}
