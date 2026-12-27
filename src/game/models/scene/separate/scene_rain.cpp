/*
 * The constructor of the rain. The rest of the effect is in src/game/models/scene.cpp.
 *
 * matching device: the class has a type of its own here, because the pointer to its virtual functions is stored after the
 * vectors; the constructor of a class with virtual functions stores it first.
 */

#include "game/types.h"

typedef int Words __attribute__((vector_size(16)));

struct RainVector {
    Words words;

    RainVector() {}
    RainVector(f32 x, f32 y, f32 z, f32 w)
    {
        Words xy;
        /* matching device: the register of the second half. */
        register Words zw asm("$14");
        /* matching device: packs floats that are in integer registers; there is no builtin for that. */
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        words = __builtin_mips5900_ppacw(zw, xy);
    }
};

extern "C" char RainEffect_vtable[];

/* RainEffect of game/models/scene.h. */
struct RainEffect {
    void *vtable;
    u128 offset;
    RainVector speed;
    RainVector fall;
    s32 count;
    s32 boxSize;

    RainEffect();
};

/* 500 drops in a box of 300 around the camera. */
RainEffect::RainEffect() : speed(0.0f, -0.008f, 0.0f, 0.0f), fall(0.0f, -20.0f, 0.0f, 0.0f)
{
    vtable = RainEffect_vtable;
    boxSize = 300;
    count = 500;
    offset = 0;
}
