#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK VehicleBoatInterface_vtable;

/* Sets up the part of the boat that other objects get for the name vehicleBoatIF. */
void VehicleBoatInterface_construct(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &VehicleBoatInterface_vtable;
}
