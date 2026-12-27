#include "common.h"

void VehicleSound_setPitch(void *, int);

/* Sets the pitch of the engine sound, 1 is normal; update raises it with the speed in every frame. */
void VehicleEntity_car_setEnginePitch(u8 *p, f32 x)
{
    VehicleSound_setPitch(p + 3376, (int)(x * 4096.0f));
}
