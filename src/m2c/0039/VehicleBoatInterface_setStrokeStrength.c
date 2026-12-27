#include "common.h"
#include "m2c_macros.h"

/* Sets how much thrust the present part of the rowing motion gives: 1 in the middle of a stroke, 0 at its ends or
 * without rowing. */
void VehicleBoatInterface_setStrokeStrength(void *arg0, f32 fparg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0xB30) = fparg0;
}
