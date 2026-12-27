#include "common.h"

extern int D_0064991C;
f32 *VehicleEntity_getConfig(void *);

/* Factor for the top speed of the vehicle, depending on the costume that the player wears. */
f32 VehicleEntity_getSpeedFactor(void *self)
{
    f32 *p = VehicleEntity_getConfig(self);
    if (p) {
        switch (D_0064991C) {
        case 1: return p[24];
        case 2: return p[22];
        case 3: return p[28];
        case 4: return p[26];
        case 5: return p[25];
        case 6: return p[23];
        }
    }
    return 1.0f;
}
