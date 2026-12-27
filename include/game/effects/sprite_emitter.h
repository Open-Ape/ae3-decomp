#ifndef GAME_EFFECTS_SPRITE_EMITTER_H
#define GAME_EFFECTS_SPRITE_EMITTER_H

/*
 * The emitter whose particles are single pictures: each particle is one square with the texture on it. The square either faces
 * the camera or lies flat in the frame of the emitter; one switch decides this for all particles of an emitter.
 */

#include "game/effects/particle.h"

/* What a sprite has on top of EmitterSettings. "PtSize" and "PtColor1" of the EmitterSettings are its size and its color. */
struct SpriteSettings : ParameterSet {
    PaddedByte directional;     /* 0x08: "PtDirectional": 1: the square lies in the plane of x and z of the emitter, 0: it faces
                                 * the camera */

    SpriteSettings();
    virtual ~SpriteSettings() {}
};

/* sizeof is 0x0C. */

typedef EmitterParts<SpriteSettings> SpriteEmitterParts;

static inline SpriteSettings *settingsOf(SpriteEmitter *emitter) { return &((SpriteEmitterParts *)emitter)->own; }
static inline const SpriteSettings *settingsOf(const SpriteEmitter *emitter)
{
    return &((const SpriteEmitterParts *)emitter)->own;
}

/* One picture. It needs no values beyond those that all particles have. */
struct SpriteParticle : BaseParticle {
    virtual ~SpriteParticle() {}
    virtual void step(const Emitter *, f32) {}
    virtual void draw(const ParticleView *view, f32 time);
};

/* sizeof is 0x140. */

struct RunningSpriteEmitter : RunningEmitter {
    RunningSpriteEmitter(RunningEffect *effect, Emitter *emitter, s32 mostParticles);
    virtual ~RunningSpriteEmitter();
    virtual Particle *makeParticle(ParticleBirth *birth);

    static void *operator new(__SIZE_TYPE__, void *place) { return place; }
    static void operator delete(void *memory) { effectHeap_release(memory); }
};

extern "C" {
void SpriteEmitter_construct(SpriteEmitter *self, const simd::Octaword *name);
/* The two ways to draw a sprite. time: its age as a part of its life, 0 to 1. */
void SpriteParticle_drawFacing(SpriteParticle *self, const ParticleView *view, f32 time);
void SpriteParticle_drawDirectional(SpriteParticle *self, const ParticleView *view, f32 time);
}

#endif
