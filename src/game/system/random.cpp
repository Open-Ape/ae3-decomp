/*
 * Random numbers for the whole game: the Mersenne Twister MT19937 (see the header).
 */
#include "game/system/random.h"

#define DEFAULT_SEED 5489
#define NUMBERS 624             /* n of the original program */
#define SHIFT 397               /* m */

extern "C" {

void Random_step(Random *self);

/* Makes the number at `index` new and goes on to the next one. */
void Random_step(Random *self)
{
    u32 i = self->index;
    u32 *number = self->state + i;
    u32 next = i + 1;
    u32 current, following, shifted;

    if (i < NUMBERS - SHIFT) {
        shifted = number[SHIFT];
        current = number[0];
        following = number[1];
    } else if (i < NUMBERS - 1) {
        shifted = number[SHIFT - NUMBERS];
        current = number[0];
        following = number[1];
    } else {
        next = 0;
        shifted = number[SHIFT - NUMBERS];
        current = number[0];
        following = self->state[0];
    }
    /* The top bit of this number and the lower 31 of the following one, moved down by one bit. */
    self->state[self->index] =
        shifted ^ ((((current >> 31) << 30) | ((following << 1) >> 2)) ^ ((following & 1) * 0x9908B0DF));
    self->index = next;
}

static inline void fillFromFirst(u32 *number)
{
    for (s32 i = 1; i < NUMBERS; i++, number++)
        *number = 1812433253 * (number[-1] ^ (number[-1] >> 30)) + i;
}

static inline void seed(Random *self, u32 seed)
{
    self->state[0] = seed;
    fillFromFirst(self->state + 1);
    self->index = 0;
    for (s32 i = 0; i < NUMBERS; i++)
        Random_step(self);
}

#ifdef VERSION_SCPS_15096
void Random_construct(Random *self, u32 first)
{
    seed(self, first);
}
#else
void Random_construct_base(Random *self)
{
    Random_setSeed(self, DEFAULT_SEED);
}

void Random_construct(Random *self)
{
    Random_setSeed(self, DEFAULT_SEED);
}
#endif

void Random_constructWithSeed_base(Random *self, u32 seed)
{
    Random_setSeed(self, seed);
}

void Random_constructWithSeed(Random *self, u32 seed)
{
    Random_setSeed(self, seed);
}

void Random_setSeed(Random *self, u32 first)
{
    seed(self, first);
}

u32 Random_next(Random *self)
{
    u32 bits = self->state[self->index];
    Random_step(self);
    bits ^= bits >> 11;
    bits ^= (bits << 7) & 0x9D2C5680;
    bits ^= (bits << 15) & 0xEFC60000;
    bits ^= bits >> 18;
    return bits;
}

s32 Random_nextPositive(Random *self)
{
    return Random_next(self) & 0x7FFFFFFF;
}

f32 Random_nextFloat(Random *self)
{
    return (f32)Random_nextPositive(self) * (1.0f / 0x80000000u);
}

s32 Random_int(Random *self, s32 low, s32 high)
{
    return Random_nextPositive(self) % (high - low) + low;
}

f32 Random_float(Random *self, f32 low, f32 high)
{
    return Random_nextFloat(self) * (high - low) + low;
}

/* PlayDemo_start calls it before it plays one of the recorded demonstrations (capture/playdemo/demo1.rec ...): with the same random
 * numbers the recording leads to the same events. */
void Random_resetGame()
{
    Random_setSeed(&gameRandom, DEFAULT_SEED);
}

/* The constructors of the global objects of this file: gameRandom. */
void random_initGlobals(s32 construct, s32 priority)
{
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0)
#ifdef VERSION_SCPS_15096
        Random_construct(&gameRandom, DEFAULT_SEED);
#else
        Random_construct(&gameRandom);
#endif
}

void random_initGlobalsEntry()
{
    random_initGlobals(1, 0xFFFF);
}
}
