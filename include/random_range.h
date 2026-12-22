#ifndef RANDOM_RANGE_H
#define RANDOM_RANGE_H

/* Random numbers, for C and C++:

     randomRange(low, high)   a number between two limits
     randomUpTo(high)         a number between zero and a limit

   The NTSC-U and PAL versions call the shared generator, func_0036F548. The Japanese version, which is older, draws the
   number in place from the random number register of the VU0. In some places it calls func_0036F548 as well: there the
   sources call that function by its name. The sources that use this file are in folders whose build.flags have
   -mvu0-use-vf1-vf31: without it the compiler has no VU0 register for the draw. */

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif
extern struct Random D_00698E48; /* the shared generator */
s32 func_0036F508(struct Random *random, s32 low, s32 high); /* a whole number below the upper limit */
f32 func_0036F548(struct Random *random, f32 low, f32 high);
#ifdef __cplusplus
}
#endif

#ifdef VERSION_SCPS_15096

typedef float RandomLanes __attribute__((vector_size(16)));

/* Draws a number from 0 up to 1 into the x lane of a vector. */
#define RANDOM_DRAW() __extension__ ({ \
    /* matching device: vf0 supplies the constant 1. */ \
    register RandomLanes one __asm__("vf0"); \
    RandomLanes drawn; \
    /* matching device: the draw (a number from 1 up to 2) is volatile, because nothing may move across it. The unset \
       vector is read as well as written, which keeps its register free of the values before it. */ \
    __asm__ volatile("vrnext.x %0,R" : "+j"(drawn)); \
    drawn = __builtin_mips5900_vsubbc(1, drawn, one, 8, drawn); \
    drawn; \
})

/* The x lane of a vector as a float. */
static inline f32 randomLane(u128 lanes)
{
    f32 x;
    /* matching device: read the low word without a conversion. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(lanes));
    return x;
}
/* The draw as a float: a number from 0 up to 1. */
#define RANDOM_UNIT() __extension__ ({ RandomLanes lanes = RANDOM_DRAW(); randomLane((u128)lanes); })

/* matching device: a function, so that the limits are evaluated before the draw. */
static inline f32 partOfRange(f32 low, f32 high, f32 part) { return low + (high - low) * part; }

static inline f32 randomRange(f32 low, f32 high) { return partOfRange(low, high, RANDOM_UNIT()); }
/* Not randomRange(0.0f, high): that would add the zero, and the retail code has no such addition. */
static inline f32 randomUpTo(f32 high) { return RANDOM_UNIT() * high; }

#else

static inline f32 randomRange(f32 low, f32 high) { return func_0036F548(&D_00698E48, low, high); }
static inline f32 randomUpTo(f32 high) { return func_0036F548(&D_00698E48, 0.0f, high); }

#endif

#endif
