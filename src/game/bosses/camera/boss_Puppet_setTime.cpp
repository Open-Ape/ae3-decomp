/*
 * A function of camera.cpp. matching device: it stands apart because it matches only without the first pass of the
 * instruction scheduler (build.flags).
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/puppet.h"

extern "C" f32 Animator_getLength(void *animator, s32 slot); /* the length of the motion in a slot */

/* Sets the time of the motion in a slot, at most to its end, and returns the time that it set. */
extern "C" f32 boss_Puppet_setTime(boss_Puppet *self, s32 slot, f32 time)
{
    f32 length = Animator_getLength(boss_Puppet_animatorOf(self), slot);
    /* matching device: the smaller of the two numbers, computed in place. */
    asm("min.s %0,%0,%1" : "+f"(length) : "f"(time));
    self->slots[slot].time = length;
    return length;
}
