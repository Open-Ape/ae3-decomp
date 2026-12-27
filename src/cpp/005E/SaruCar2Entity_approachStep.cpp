#include "common.h"

extern "C" {

/* Brings the speed of the car on its path closer to the wanted one by a limited amount; called once per update. */
void SaruCar2Entity_approachStep(f32 *p, f32 target, f32 step)
{
    f32 delta = target - p[108];
    if (delta > step)
        delta = step;
    else
        delta = delta >? -step;
    p[108] += delta;
}
}
