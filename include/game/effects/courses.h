#ifndef GAME_EFFECTS_COURSES_H
#define GAME_EFFECTS_COURSES_H

/*
 * What the sources of the emitters and of the running effects share: drawing the random numbers of a setting (TimeFloat) as a
 * course (emitter.h), and the single numbers of a vector.
 */

#include "game/effects/emitter.h"
#include "effect_random.h"

extern "C" {
void *malloc_alloc_allocate(u32 size);          /* MallocMemory::allocate */
f32 simd_getX(u128 v);              /* the x and the z of a vector; simd_getY is y */
f32 simd_getZ(u128 v);
}

static inline __attribute__((always_inline)) void setCourse(FloatCourse *out, f32 start, f32 change, const EffectCurve *curve)
{
    FloatCourse course;
    course.start = start;
    course.change = change;
    course.curve = curve;
    *out = course;
}

/*
 * Draws a number once; it then runs over the life of the emitter or of the effect.
 * matching device: a macro, so that the limits are addressed from the object that holds the setting.
 */
#define DRAW_COURSE(out, setting)                                                                                             \
    {                                                                                                                         \
        FloatCourse *target = (out);                                                                                          \
        const EffectCurve *curve = &(setting).curve;                                                                          \
        f32 start = (setting).limits[0] + ((setting).limits[1] - (setting).limits[0]) * randomUnit();                         \
        f32 end = (setting).limits[2] + ((setting).limits[3] - (setting).limits[2]) * randomUnit();                           \
        f32 change;                                                                                                           \
        if ((setting).curve.offset.on)                                                                                        \
            change = end;                                                                                                     \
        else                                                                                                                  \
            change = end - start;                                                                                             \
        setCourse(target, start, change, curve);                                                                              \
    }

/* matching device: the number is an integer on its way from the vector to the floating-point unit. */
static inline f32 lowWord(u128 v)
{
    s32 word;
    asm("sll %0,%1,0" : "=r"(word) : "r"(v));
    union { s32 word; f32 value; } low;
    low.word = word;
    return low.value;
}
static inline u128 upperHalf(u128 v) { return (u128)__builtin_mips5900_pcpyud((VecPairs)v, (VecPairs)(s128)0); }
static inline f32 laneY(u128 v) { return lowWord((u128)__builtin_mips5900_prot3w((VecWords)v)); }
static inline f32 laneZ(u128 v) { return lowWord(upperHalf(v)); }
static inline f32 laneW(u128 v) { return laneY(upperHalf(v)); }
static inline f32 getW(u128 v) { return getY(upperHalf(v)); }
/* matching device: from the other type of vector, so that the compiler does not share the upper half with that of getZ. */
static inline f32 getW(Vec v)
{
    VecWords upper = (VecWords)__builtin_mips5900_pcpyud((VecPairs)v, (VecPairs)(s128)0);
    return getX((u128)__builtin_mips5900_prot3w(upper));
}

static inline simd::Vector vector(u128 v)
{
    simd::Vector result;
    result.quad = v;
    return result;
}

/* Once an effect has a time limit, it is about to end. */
static inline u8 hasTimeLimit(const RunningEffect *effect)
{
    return effect->timeLimit >= 0.0f;
}

/* The placement with the size in it. */
static inline Matrix matrixOf(const EffectPlacement *placement)
{
    Matrix m;
    EffectPlacement_getMatrix(placement, &m);
    return m;
}

#endif
