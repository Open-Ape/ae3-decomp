/*
 * Sine, cosine, tangent and arc tangent by polynomials. The first three take away the nearest multiple of pi/2; what is left
 * lies between -pi/4 and pi/4, where short polynomials are exact, and the number of quarter turns says which one it takes.
 */
#include "game/system/fast_math.h"

#define PI_4 0.7853981853f
#define PI_2 1.570796371f
#define TWO_OVER_PI 0.6366197467f

/* Between -pi/4 and pi/4. */
static inline f32 cosPolynomial(f32 x)
{
    f32 square = x * x;
    return (square * -0.499999702f + 1.0f) + (square * -0.001366096898f + 0.04166105017f) * (square * square);
}

static inline f32 sinPolynomial(f32 x)
{
    f32 square = x * x;
    return ((square * -0.1666666269f + 1.0f) + (square * -0.000195870758f + 0.008332704194f) * (square * square)) * x;
}

/* matching device: the two conversions stay in the FPU; the compiler always goes through a general register. */
static inline f32 truncate(f32 x)
{
    f32 whole;
    asm volatile("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(whole) : "f"(x));
    return whole;
}

extern "C" {

f32 fastSin(f32 angle)
{
    f32 sign = (angle < 0.0f) ? -1.0f : 1.0f;
    f32 result;

    angle = __builtin_fabsf(angle);
    asm volatile("");   /* matching device: the absolute value is taken before anything else. */
    f32 quarters = truncate((angle + PI_4) * TWO_OVER_PI);
    s32 quadrant = (s32)quarters;
    angle = angle - quarters * PI_2;
    switch (quadrant & 3) {
    case 0:
        result = sinPolynomial(angle);
        break;
    case 1:
        return cosPolynomial(angle) * sign;
    case 2:
        result = sinPolynomial(-angle);
        break;
    default:
        result = -cosPolynomial(angle);
        break;
    }
    return result * sign;
}

f32 fastCos(f32 angle)
{
    angle = __builtin_fabsf(angle);
    asm volatile("");   /* matching device: the absolute value is taken before anything else. */
    f32 quarters = truncate((angle + PI_4) * TWO_OVER_PI);
    s32 quadrant = (s32)quarters;
    angle = angle - quarters * PI_2;
    switch (quadrant & 3) {
    case 0:
        return cosPolynomial(angle);
    case 1:
        return sinPolynomial(-angle);
    case 2:
        return -cosPolynomial(angle);
    default:
        return sinPolynomial(angle);
    }
}

f32 fastTan(f32 angle)
{
    f32 sign = (angle < 0.0f) ? -1.0f : 1.0f;
    f32 result;

    asm volatile("");   /* matching device: the sign is found before the absolute value. */
    angle = __builtin_fabsf(angle);
    asm volatile("");   /* matching device: the absolute value is taken before anything else. */
    f32 quarters = truncate((angle + PI_4) * TWO_OVER_PI);
    u8 odd = (s32)quarters & 1;
    angle = angle - quarters * PI_2;
    if (odd) {
        /* tan(x + pi/2) = -1/tan(x) */
        result = -((angle * angle * -0.02421680838f - 0.3329300582f) * angle + 1.0f / angle);
    } else {
        f32 square = angle * angle;
        result = ((square * 0.3349616528f + 1.0f) + (square * 0.09215158224f + 0.1180663481f) * (square * square)) * angle;
    }
    return result * sign;
}

f32 fastAtanUpToOne(f32 x);

f32 fastAtan(f32 x)
{
    if (x < -1.0f)
        return fastAtanUpToOne(-1.0f / x) - 1.5707964f;
    if (x < 0.0f)
        return -fastAtanUpToOne(-x);
    if (x < 1.0f)
        return fastAtanUpToOne(x);
    return 1.5707964f - fastAtanUpToOne(1.0f / x);
}

static inline f32 atanPolynomial(f32 x, f32 c7, f32 c3, f32 c5)
{
    f32 square = x * x;
    f32 fourth = square * square;
    return ((square * c3 + 1.0f) + (square * c7 + c5) * fourth) * x;
}

/* The arc tangent for 0 to 1: one polynomial for each part of the curve. */
f32 fastAtanUpToOne(f32 x)
{
    if (x <= 0.5f)
        return atanPolynomial(x, -0.08646863699f, -0.3329507411f, 0.1901903152f);
    if (x <= 0.75f)
        return atanPolynomial(x, -0.04538825527f, -0.3254481256f, 0.1553059518f);
    return atanPolynomial(x, -0.0321042724f, -0.3181274831f, 0.1356195062f);
}
}
