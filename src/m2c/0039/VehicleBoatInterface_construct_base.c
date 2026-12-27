#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK VehicleBoatInterface_vtable;

/* Constructor for derived classes: remembers the boat that this part belongs to. */
void VehicleBoatInterface_construct_base(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &VehicleBoatInterface_vtable;
}
