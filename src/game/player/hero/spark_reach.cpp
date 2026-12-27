/*
 * The reach of the lightning of Cyber Ace (HeroSpark::strike). In the original this table lies among the constants of hero.cpp.
 * It has its own file because one unused constant of the original (4.0) is missing in hero.cpp: with the table there, the
 * constants would end at another place.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/hero.h"

const SparkReach sparkReach = {{{30.0f, 6.0f}, {30.0f, 12.0f}, {30.0f, 20.0f}}};
