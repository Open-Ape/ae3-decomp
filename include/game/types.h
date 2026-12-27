#ifndef GAME_TYPES_H
#define GAME_TYPES_H

/*
 * Types that all shared headers of the game use, with names that are valid in C and in C++.
 */

#include "common.h"

/* True or false in one byte. */
#ifdef __cplusplus
typedef bool b8;
#else
typedef _Bool b8;
#endif

/* A pointer to a method as the compiler keeps it: the function, or for a virtual one its place in the table plus 1, and what
 * is added to `this`. Objects that run through steps keep the method that is called next. In C++ such a member can be declared
 * as what it is, void (Class::*next)(). */
typedef struct MethodPointer {
    const void *function;
    s32 adjustment;
} MethodPointer;

#ifdef __cplusplus

namespace simd {

/* 32 bytes: eight words. Texts of up to 31 characters, compared as two 128-bit integers: names of objects, models,
 * bones, sounds. Octaword_fromText makes one from a C string. */
struct Octaword {
    u128 lo, hi;
};

/* What the VU0 builtins of the compiler take. */
typedef float Floats __attribute__((vector_size(16)));

/* Four floats in one 128-bit register: positions, directions, colors. A class around a 128-bit integer: it is passed and
 * returned in a register, and the compiler may move its loads and stores past those of other types, as retail does.
 *
 * It becomes a u128 or a Floats wherever one of them is expected, so a = b, f(a) and __builtin_mips5900_vadd(15, a, b, a) need
 * no cast. Only an explicit cast to a vector type goes through the member: (Vec)position.quad.
 *
 * It has no constructors. With one, every struct that contains a matrix of four vectors gets a constructor as a function of
 * its own, which retail does not have. */
#ifndef SIMD_VECTOR_AS_FLOATS
struct Vector {
    u128 quad;

    Vector &operator=(u128 value) { quad = value; return *this; }
    Vector &operator=(Floats value) { (Floats &)quad = value; return *this; }
    operator const u128 &() const { return quad; }
    operator const Floats &() const { return (const Floats &)quad; }
};
#else
/* matching device: for a few sources that match only with a plain vector type, whose accesses conflict with all others. Such
 * a source cannot share a file with others yet. */
typedef Floats Vector;
#endif

}

/* The same two types under names that C has as well, for headers that both languages include. */
typedef simd::Vector SimdVector;
typedef simd::Octaword SimdOctaword;

#else

typedef struct {
    u128 lo, hi;
} Octaword;

/* The names for headers that C and C++ share. C has no classes: a vector is the plain 128-bit integer that is the member of
 * simd::Vector in C++. It lies in the same registers and its accesses conflict with the same ones, which would not be so for
 * a vector type of the compiler; cast it to one for the VU0 builtins. */
typedef u128 SimdVector;
typedef Octaword SimdOctaword;

#endif

#endif
