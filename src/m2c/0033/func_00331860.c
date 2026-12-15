#include "common.h"

float func_00331860(float x)
{
    float half = 0.5f;
    if (x < half) {
        float t = x + x;
        return t * t * half;
    }
    float y = x - half;
    y += y;
    /* matching device: compute 2y - y*y in the EE accumulator */
    float v;
    asm("adda.s %1,%1\n\tmsub.s %0,%1,%1" : "=f"(v) : "f"(y));
    return v * half + half;
}
