#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK VehicleBoatInterface_vtable;

/* Destructor of the part vehicleBoatIF that also frees its memory. */
void VehicleBoatInterface_delete(M2C_UNK **arg0) {
    *arg0 = &VehicleBoatInterface_vtable;
    operator_delete(arg0);
}
