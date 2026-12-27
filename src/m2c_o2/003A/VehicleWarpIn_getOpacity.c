#include "common.h"

typedef struct { float value; u8 active; } State;

/* How visible the appearing vehicle is: it fades in during the first second, afterwards it is 1. */
float VehicleWarpIn_getOpacity(State *p)
{
    /* matching device: keep the default value and the EE clamp in separate registers */
    float limit = 1.0f;
    asm("" : "+f"(limit));
    if (p->active && p->value < 1.0f) {
        float v;
        /* matching device: clamp with the EE max.s and min.s instructions */
        asm("max.s %0,%1,%2" : "=f"(v) : "f"(p->value), "f"(0.0f));
        asm("min.s %0,%1,%2" : "=f"(v) : "f"(v), "f"(1.0f));
        return v;
    }
    return limit;
}
