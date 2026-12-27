#ifndef EFFECT_RANDOM_H
#define EFFECT_RANDOM_H

/* Random numbers of the particle effects, for C++ sources: randomUnit() is from 0 up to 1, and so is each lane of
   randomVector(). The Japanese version has no generators of its own for the effects: it draws from the shared ones. */

#include "common.h"

typedef float EffectVector __attribute__((vector_size(16)));

#ifdef VERSION_SCPS_15096
extern "C" {
extern struct Random gameRandom;
f32 Random_nextFloat(struct Random *);
EffectVector randomVectorZeroToOne();
}
static inline f32 randomUnit() { return Random_nextFloat(&gameRandom); }
static inline EffectVector randomVector() { return randomVectorZeroToOne(); }
#else
extern "C" {
f32 effects_random();
EffectVector effects_randomVector();
}
static inline f32 randomUnit() { return effects_random(); }
static inline EffectVector randomVector() { return effects_randomVector(); }
#endif

#endif
