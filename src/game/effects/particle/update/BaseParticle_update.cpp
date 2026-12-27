/* A function of particle.cpp in a file of its own, because it needs -fno-schedule-insns. */
#include "game/effects/particle.h"

extern "C" void BaseParticle_updatePicture(BaseParticle *self, const Emitter *element, f32 time);

/* Called by ParticleList for each particle in each field. Returns ELEMENT_ENDED when its life is over. */
extern "C" s32 BaseParticle_update(BaseParticle *self, const Emitter *element, f32 seconds)
{
    f32 none = 0.0f;
    f32 time = self->time / self->life;
    BaseParticle_updatePicture(self, element, (time >? none) <? 1.0f);
    /* matching device: the second argument is copied before the table is read. */
    register const Emitter *forwarded asm("a1");
    __asm__("move %0,%1" : "=r"(forwarded) : "r"(element));
    self->step(forwarded, seconds);
    self->time += seconds;
    if (self->life <= self->time)
        return ELEMENT_ENDED;
    return 0;
}
