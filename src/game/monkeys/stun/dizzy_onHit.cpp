/*
 * Hits on a monkey that is dizzy (stun.h). The two functions stand apart from stun.cpp because each compares with a constant that another
 * function of the original file uses as well, and the compiler makes only one of it if both are written in the same way.
 */
#define SIMD_VECTOR_AS_FLOATS
#include "game/monkeys/stun.h"

/* A hit as five times 16 bytes, for a copy that reads and writes in turns. */
struct HitWords {
    u128 words[5];
};

namespace monkey {

/* It cannot be hit again before it sees stars. */
s32 DizzyProcess::onHit(Entity *, const Hit *)
{
    static const Step first = &DizzyProcess::stagger;
    return isAt(first) ? HIT_WITHOUT_EFFECT : HIT_UNDECIDED;
}

/* A hit wakes it up and throws it away. */
s32 FallProcess::onHit(Entity *source, const Hit *hit)
{
    static const Step stars = &FallProcess::seeStars;
    if (isAt(stars)) {
        wasHit = true;
        *(HitWords *)&this->hit = *(const HitWords *)hit;
        return HIT_TAKEN;
    }
    return task.onHit(source, hit);
}

}
