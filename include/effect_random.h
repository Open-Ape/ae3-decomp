#ifndef EFFECT_RANDOM_H
#define EFFECT_RANDOM_H

/* Random numbers of the particle effects, for C++ sources: randomUnit() is from 0 up to 1, and so is each lane of
   randomVector(). The Japanese version has no generators of its own for the effects: it draws from the shared ones. */

#include "common.h"

typedef float EffectVector __attribute__((vector_size(16)));

#ifdef VERSION_SCPS_15096
extern "C" {
extern struct Random D_00698E48;
f32 func_0036F4D4(struct Random *);
EffectVector func_00359DE4();
}
static inline f32 randomUnit() { return func_0036F4D4(&D_00698E48); }
static inline EffectVector randomVector() { return func_00359DE4(); }
#else
extern "C" {
f32 func_00168DAC();
EffectVector func_00168DF0();
}
static inline f32 randomUnit() { return func_00168DAC(); }
static inline EffectVector randomVector() { return func_00168DF0(); }
#endif

#endif
