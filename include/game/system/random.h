#ifndef GAME_SYSTEM_RANDOM_H
#define GAME_SYSTEM_RANDOM_H

#include "common.h"

/*
 * Random numbers: the Mersenne Twister MT19937 of Matsumoto and Nishimura. When a number is taken, only its place in
 * `state` is filled again; the original program makes all 624 new at once, which takes long in one call out of 624.
 */
struct Random {
    u32 state[624];             /* 0x000 */
    u32 index;                  /* 0x9C0: the place of the next number to take, 0 to 623 */
};

/* sizeof is 0x9C4. */

extern "C" {
/* The numbers for nearly everything in the game. They always begin with the same seed. Only the particle effects have generators of
 * their own (include/effect_random.h), except in the Japanese version. */
extern Random gameRandom;

/* The constructor without a seed takes 5489, the one of the original program. The Japanese version has a default argument. */
#ifdef VERSION_SCPS_15096
void Random_construct(Random *self, u32 seed);
#else
void Random_construct(Random *self);
#endif
void Random_constructWithSeed(Random *self, u32 seed);
void Random_setSeed(Random *self, u32 seed);
/* Lets gameRandom begin from the start again. Called before a recorded demonstration is played. */
void Random_resetGame();

/* 32 random bits, and the same without the sign. */
u32 Random_next(Random *self);
s32 Random_nextPositive(Random *self);
/* 0.0 to 1.0. */
f32 Random_nextFloat(Random *self);
/* An integer from low to high - 1. */
s32 Random_int(Random *self, s32 low, s32 high);
/* A number from low to high. */
f32 Random_float(Random *self, f32 low, f32 high);
}

#endif
