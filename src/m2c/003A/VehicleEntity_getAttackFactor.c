#include "common.h"

extern int D_0064991C;
f32 *VehicleEntity_getConfig(void *);

/* Factor for the strength of the vehicle's weapons, depending on the costume that the player wears; nothing calls it. */
f32 VehicleEntity_getAttackFactor(void *self)
{
    f32 *p = VehicleEntity_getConfig(self);
    if (p) {
        switch (D_0064991C) {
        case 1: return p[10];
        case 2: return p[8];
        case 3: return p[14];
        case 4: return p[12];
        case 5: return p[11];
        case 6: return p[9];
        }
    }
    return 1.0f;
}
