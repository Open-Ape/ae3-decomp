#include "common.h"
#include "m2c_macros.h"

void VehicleSound_stop(void *);

/* Chooses which sound this slot of a vehicle plays, and whether it may start again while it is still heard; called
 * when the car is made. */
void VehicleSound_setSound(void *p, const s128 *src, _Bool value)
{
    VehicleSound_stop(p);
    M2C_FIELD(p, _Bool *, 0x20) = value;
    M2C_FIELD(p, s128 *, 0) = src[0];
    M2C_FIELD(p, s128 *, 0x10) = src[1];
}
