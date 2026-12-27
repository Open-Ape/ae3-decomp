#include "common.h"

/* Fill three constant vector tables: nine pairs of points around a circle (one
   at y = 0, one at y = 1), sixteen copies of a unit square, and 64 white
   vectors. */

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack two float bit patterns into the low lanes with one
   instruction; the float inputs stay in general registers. */
static inline s128 packPair(f32 high, f32 low)
{
    s128 pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}

static inline s128 packVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = packPair(y, x);
    s128 zw = packPair(w, z);
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Vector {
    s128 value;

    Vector() {}
    Vector(f32 x, f32 y, f32 z, f32 w) { value = packVector(x, y, z, w); }
};

extern "C" {
extern Vector D_00745290[];
extern Vector D_00745690[];
extern Vector D_00745A90[];
f32 fastCos(f32 angle) throw();
f32 fastSin(f32 angle) throw();
}

/* Calculates the round piece from which ropes are drawn: nine pairs of points around a circle with radius 1 and height
 * 1, all white. */
extern "C" void trapRender_buildCylinder()
{
    s32 index = 0;
    for (s32 step = 0; step < 9; step++) {
        f32 angle = step * 0.7853982f;
        D_00745290[index] = Vector(fastCos(angle), 0.0f, fastSin(angle), 1.0f);
        D_00745290[index + 1] = Vector(fastCos(angle), 1.0f, fastSin(angle), 1.0f);
        index += 2;
    }

    index = 0;
    for (u32 square = 0; square < 16; square++) {
        D_00745690[index] = Vector(0.0f, 0.0f, 1.0f, 1.0f);
        D_00745690[index + 1] = Vector(1.0f, 0.0f, 1.0f, 1.0f);
        D_00745690[index + 2] = Vector(0.0f, 1.0f, 1.0f, 1.0f);
        D_00745690[index + 3] = Vector(1.0f, 1.0f, 1.0f, 1.0f);
        index += 4;
    }

    for (u32 i = 0; i < 64; i++) {
        D_00745A90[i] = Vector(1.0f, 1.0f, 1.0f, 1.0f);
    }
}
