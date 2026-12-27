/*
 * The emitter whose particles are lines (see polyline_emitter.h), in three classes as for all emitters:
 *   PolylineEmitter         the description out of the file, with its settings
 *   RunningPolylineEmitter  made of it when its time comes in a playing effect
 *   PolylineParticle        one line (polyline_emitter/PolylineParticle.cpp)
 */
#include "game/effects/polyline_emitter.h"

extern "C" {
extern const void *PolylineEmitter_vtable[];
void PolylineParticle_construct(PolylineParticle *self, const ParticleBirth *birth);
}

/* matching device: without throw() the compiler does not test the place for 0. */
inline void *operator new(__SIZE_TYPE__, PolylineSettings *place) { return place; }

/* Registers the settings with their ranges and defaults. (One expression: see EfxDevInfo::EfxDevInfo.) */
PolylineSettings::PolylineSettings()
{
    add(this, new NewTimeColor(EffectName("PtColor2"), &secondColor)),
    add(this, new ByteParameter(EffectName("PtHistory"), &history.value, 1, 64, 1, 1)),
    add(this, new ByteParameter(EffectName("PtHistStep"), &historyStep.value, 0, 99, 1, 0)),
    add(this, new ByteParameter(EffectName("PtHistDiv"), &divisions.value, 1, 16, 1, 1)),
    add(this, new ByteParameter(EffectName("PtMoveWhole"), &moveWhole, 0, 1, 1, 0)),
    add(this, new ByteParameter(EffectName("PtDirectional"), &directional, 0, 1, 1, 0));
}

extern "C" {

static inline void construct(PolylineEmitter *self, const simd::Octaword *name)
{
    Emitter_construct_base(self, name, "PolylineEmitter");
    *(const void ***)self = PolylineEmitter_vtable;
    new (settingsOf(self)) PolylineSettings;
}

void PolylineEmitter_construct_base(PolylineEmitter *self, const simd::Octaword *name)
{
    construct(self, name);
}

/* Called while a file of an effect is read, for each <Element> of this class. */
void PolylineEmitter_construct(PolylineEmitter *self, const simd::Octaword *name)
{
    construct(self, name);
}

static inline void destruct(PolylineEmitter *self)
{
    EmitterDestructor last(self);
    *(const void ***)self = PolylineEmitter_vtable;
    settingsOf(self)->PolylineSettings::~PolylineSettings();
}

void PolylineEmitter_destruct_base(PolylineEmitter *self)
{
    destruct(self);
}

void PolylineEmitter_destruct(PolylineEmitter *self)
{
    destruct(self);
}

void PolylineEmitter_delete(PolylineEmitter *self)
{
    *(const void ***)self = PolylineEmitter_vtable;
    settingsOf(self)->PolylineSettings::~PolylineSettings();
    Emitter_destruct_base(self);
    operator delete(self);
}

/* The copy constructor of PolylineEmitter. */
struct PolylineEmitterCopy {
    u8 object[sizeof(PolylineEmitter)];

    PolylineEmitterCopy(const PolylineEmitter &from)
    {
        PolylineEmitter *self = (PolylineEmitter *)this;
        Element_constructCopy(self, &from);
        *(const void ***)self = Emitter_vtable;
        EmitterSettings_construct(&self->emission);
        Emitter_assign(self, &from);
        *(const void ***)self = PolylineEmitter_vtable;
        new (settingsOf(self)) PolylineSettings;
        if (self != &from)
            PolylineSettings_assign(settingsOf(self), settingsOf(&from));
    }
};

/* A copy with another name. No caller is known; probably it was for the effects editor. */
PolylineEmitter *PolylineEmitter_clone(const PolylineEmitter *self, const simd::Octaword &name)
{
    PolylineEmitter *copy = (PolylineEmitter *)new PolylineEmitterCopy(*self);
    if (copy)
        copy->name = name;
    return copy;
}

/* Called when the birth time of the emitter has come in a playing effect. 0 if there is no memory. */
RunningElement *PolylineEmitter_start(PolylineEmitter *self, RunningEffect *effect)
{
    void *place = effectHeap_allocate(sizeof(RunningPolylineEmitter));
    return place ? new (place) RunningPolylineEmitter(effect, self, MOST_PARTICLES) : 0;
}

/* Called for each tag inside <Element>: sets the value with this name. */
s32 PolylineEmitter_read(PolylineEmitter *self, const simd::Octaword *name, ParameterText *text)
{
    s32 state;
    if (Emitter_read(self, name, text) & EFFECT_FAILED)
        state = ParameterSet_read(settingsOf(self), name, text) ? 0 : EFFECT_FAILED;
    else
        state = 0;
    return state;
}

s32 PolylineEmitter_load(PolylineEmitter *self)
{
    /* matching device: the register and the empty asm hide that the bit is already the answer. */
    register s32 failed asm("t7") = Emitter_load(self) & EFFECT_FAILED;
    asm("" : "+r"(failed));
    return failed ? EFFECT_FAILED : 0;
}

void PolylineEmitter_releaseParameters(PolylineEmitter *self)
{
    ParameterSet_clear(settingsOf(self));
    Emitter_releaseParameters(self);
}

}

RunningPolylineEmitter::RunningPolylineEmitter(RunningEffect *effect, Emitter *emitter, s32 mostParticles)
    : RunningEmitter(effect, emitter, mostParticles)
{
}

RunningPolylineEmitter::~RunningPolylineEmitter()
{
}

/* Called by the emitter for each particle that is due. */
Particle *RunningPolylineEmitter::makeParticle(ParticleBirth *birth)
{
    Particle *place = (Particle *)effectHeap_allocate(sizeof(PolylineParticle));
    Particle *made;
    if (place) {
        PolylineParticle_construct((PolylineParticle *)place, birth);
        made = place;
    } else {
        made = 0;
    }
    return made;
}

/* The class PolylineParticle: polyline_emitter/PolylineParticle.cpp */

/* The inline functions. */

/* All values, but not the parameters. */
extern "C" PolylineSettings *PolylineSettings_assign(PolylineSettings *self, const PolylineSettings *from)
{
    self->secondColor = from->secondColor;
    self->history.value = from->history.value;
    self->historyStep.value = from->historyStep.value;
    self->divisions.value = from->divisions.value;
    self->moveWhole = from->moveWhole;
    self->directional = from->directional;
    return self;
}
