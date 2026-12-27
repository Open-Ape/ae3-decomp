#ifndef GAME_EFFECTS_CYLINDER_EMITTER_H
#define GAME_EFFECTS_CYLINDER_EMITTER_H

/*
 * The emitter whose particles are rings: the wall of a cylinder or of a cone around the y axis, with the texture wound once
 * around it. Probably for shock waves and columns of light.
 */

#include "game/effects/particle.h"

/* What a cylinder has on top of EmitterSettings. All four TimeFloats run over the life of a particle. "PtColor1" and "PtSize"
 * of the EmitterSettings are the color and the radius of the bottom edge. */
struct CylinderSettings : ParameterSet {
    /* It is 3 before the settings are registered. */
    struct Sides : PaddedByte {
        Sides() { value = 3; }
    };

    TimeVector secondColor;     /* 0x10: "PtColor2": of the top edge */
    TimeFloat topRadius;        /* 0x70: "PtSize2" */
    TimeFloat bottomHeight;     /* 0x88: "PtHeight": the y of the bottom edge */
    TimeFloat topHeight;        /* 0xA0: "PtHeight2" */
    Sides sides;                /* 0xB8: "PtDiv": of how many quads the ring is made, 3 to 32 */

    CylinderSettings();
    virtual ~CylinderSettings() {}
};

/* sizeof is 0xC0. */

typedef EmitterParts<CylinderSettings> CylinderEmitterParts;

static inline CylinderSettings *settingsOf(CylinderEmitter *emitter) { return &((CylinderEmitterParts *)emitter)->own; }
static inline const CylinderSettings *settingsOf(const CylinderEmitter *emitter)
{
    return &((const CylinderEmitterParts *)emitter)->own;
}

struct CylinderParticle : BaseParticle {
    ParticleColor secondColor;/* 0x140: of the top edge */
    ParticleFloat topRadius;  /* 0x170 */
    ParticleFloat bottomHeight; /* 0x17C */
    ParticleFloat topHeight;  /* 0x188 */

    virtual ~CylinderParticle();
    virtual void step(const Emitter *, f32) {}
    virtual void draw(const ParticleView *view, f32 time);
};

/* sizeof is 0x1A0. */

struct RunningCylinderEmitter : RunningEmitter {
    RunningCylinderEmitter(RunningEffect *effect, Emitter *emitter, s32 mostParticles);
    virtual ~RunningCylinderEmitter();
    virtual Particle *makeParticle(ParticleBirth *birth);

    static void *operator new(__SIZE_TYPE__, void *place) { return place; }
    static void operator delete(void *memory) { effectHeap_release(memory); }
};

extern "C" {
void CylinderEmitter_construct(CylinderEmitter *self, const simd::Octaword *name);
CylinderSettings *CylinderSettings_assign(CylinderSettings *self, const CylinderSettings *from);
}

#endif
