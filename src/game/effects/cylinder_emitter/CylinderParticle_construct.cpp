/*
 * The constructor of a ring. It stands apart from cylinder_emitter.cpp only because of its constant 1.0, which in the original
 * lies in front of those of CylinderParticle::draw.
 */
#include "game/effects/cylinder_emitter.h"

extern "C" const void *CylinderParticle_vtable[];

/* The random values of a ring are drawn once, at its birth. The two copies of the constructor are not quite the same. */
extern "C" void CylinderParticle_construct_base(CylinderParticle *self, const ParticleBirth *birth)
{
    BaseParticle_construct(self, birth);
    *(const void ***)self = CylinderParticle_vtable;
    const CylinderEmitterParts *emitter = (const CylinderEmitterParts *)birth->element;
    const CylinderSettings *settings = &emitter->own;
    self->secondColor = pickSecondColor(emitter, true);
    PICK_COURSE(self->topRadius, emitter->own.topRadius);
    PICK_COURSE(self->bottomHeight, settings->bottomHeight);
    PICK_COURSE(self->topHeight, settings->topHeight);
}

extern "C" void CylinderParticle_construct(CylinderParticle *self, const ParticleBirth *birth)
{
    BaseParticle_construct(self, birth);
    *(const void ***)self = CylinderParticle_vtable;
    const CylinderEmitterParts *emitter = (const CylinderEmitterParts *)birth->element;
    const CylinderSettings *settings = &emitter->own;
    self->secondColor = pickSecondColor(emitter, false);
    PICK_COURSE(self->topRadius, emitter->own.topRadius);
    PICK_COURSE(self->bottomHeight, settings->bottomHeight);
    PICK_COURSE(self->topHeight, settings->topHeight);
}
