#ifndef GAME_SYSTEM_FAST_MATH_H
#define GAME_SYSTEM_FAST_MATH_H

#include "common.h"

/*
 * Sine, cosine, tangent and arc tangent by short polynomials: faster than those of the C library, and exact enough for
 * movements and pictures. Angles are in radians. They can be larger than a full turn, but
 * the result gets less exact with each turn.
 */
extern "C" {
f32 fastSin(f32 angle);
f32 fastCos(f32 angle);
f32 fastTan(f32 angle);
/* The angle between -pi/2 and pi/2 whose tangent is x. */
f32 fastAtan(f32 x);
}

#endif
