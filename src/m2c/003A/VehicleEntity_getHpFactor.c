#include "common.h"

extern int D_0064991C;
f32 *VehicleEntity_getConfig(void *);

/* Factor for the damage to the vehicle, depending on the costume that the player wears; used when the tank or the
 * robot is hit. */
f32 VehicleEntity_getHpFactor(void *self)
{
    f32 *p = VehicleEntity_getConfig(self);
    if (p) {
        switch (D_0064991C) {
        case 1: return p[17];
        case 2: return p[15];
        case 3: return p[21];
        case 4: return p[19];
        case 5: return p[18];
        case 6: return p[16];
        }
    }
    return 1.0f;
}
