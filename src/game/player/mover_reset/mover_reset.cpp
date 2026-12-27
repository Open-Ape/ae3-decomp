/* Mover_reset of the Mover (mover.cpp). matching device: a file of its own because of -fno-strict-aliasing and the length of
 * the compiler's list of open stores (build.flags), which the order of the stores needs. */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/mover_functions.h"
#include "game/player/turning.h"

/* A glide stays at a number. */
#define HOLD_ANGLE(track, zero) \
    do { \
        (track).start = (track).end = (track).value = (zero); \
        (track).duration = (zero); \
        (track).time = (zero); \
    } while (0)

/* Takes away the offset, the turns beside the direction, the shake and the pivot; the scale is 1. The position, the direction and
 * the speed stay. */
void Mover_reset(Mover *self)
{
    self->offset.flat.duration = 0.0f;
    self->shift = 0;
    f32 zero = self->offset.flat.duration;
    self->offset.flat.value = 0;
    /* matching device: written as a whole number. */
    (s32 &)self->offset.flat.time = 0;
    u128 one = makeVec(1.0f, 1.0f, 1.0f, zero);
    self->offset.height.value = zero;
    self->offset.height.end = zero;
    self->offset.flat.end = 0;
    /* The same with y 0, as onLevel. matching device: written out, because of the register. */
    register u128 low asm("t7");
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(zero), "r"(one));
    u128 level = (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((VectorHalves)one, (VectorHalves)one), (VectorHalves)low);
    self->offset.height.start = zero;
    self->scale.flat.value = level;
    self->offset.flat.start = 0;
    self->scale.flat.end = level;
    self->scale.flat.start = level;
    self->offset.height.duration = zero;
    self->offset.height.time = zero;
    HOLD_ANGLE(self->turn, zero);
    HOLD_ANGLE(self->tilt, zero);
    HOLD_ANGLE(self->lean, zero);
    self->scale.flat.duration = zero;
    self->scale.flat.time = zero;
    /* matching device: called with a vector of the vector unit. */
    f32 height = ((f32 (*)(Vector))simd_getY)((Vector)one);
    self->scale.height.value = height;
    self->scale.height.end = height;
    self->shake = 0;
    self->scale.height.start = height;
    self->pivot = 0;
    self->scale.height.duration = zero;
    self->scale.height.time = zero;
}
