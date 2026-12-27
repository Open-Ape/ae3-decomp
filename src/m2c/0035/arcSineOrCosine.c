#include "common.h"

/* Arc sine (acos == 0) or arc cosine (acos != 0) of x, by a rational approximation on |x| <= 0.5. */
extern const f32 D_00713A58[2];
extern const f32 D_00713A60[2];

/* Returns the arc sine or the arc cosine of a number in radians; 0 if the number is outside of -1 to 1. */
f32 arcSineOrCosine(f32 x, s32 acos)
{
    u32 bits = *(u32 *)&x;
    s32 exponent = (bits >> 23) & 0xFF;
    u32 sign = bits & 0x80000000;
    s32 index;
    f32 y = x;
    f32 result, g, num, den;

    if (sign)
        y = -x;
    if (exponent < 0x73) {
        index = acos;
        result = y;
    } else {
        if (exponent < 0x7E) {
            index = acos;
            g = y * y;
            num = (g * -0.5044005513191223f + 0.933935821056366f) * g;
            den = (g + -5.54846715927124f) * g + 5.603630065917969f;
        } else if (exponent < 0x7F || (exponent == 0x7F && !(bits & 0x7FFFFF))) {
            index = 1 - acos;
            g = (1.0f - y) * 0.5f;
            y = __builtin_sqrtf(g) * -2.0f;
            num = (g * -0.5044005513191223f + 0.933935821056366f) * g;
            den = (g + -5.54846715927124f) * g + 5.603630065917969f;
        } else {
            return 0.0f;
        }
        result = y + y * (num / den);
    }
    if (acos == 0) {
        result = D_00713A58[index] + result + D_00713A58[index];
        if (sign)
            result = -result;
        return result;
    }
    if (sign)
        return D_00713A60[index] + result + D_00713A60[index];
    return D_00713A58[index] - result + D_00713A58[index];
}
