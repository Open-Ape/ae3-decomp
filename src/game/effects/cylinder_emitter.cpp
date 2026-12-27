/*
 * The emitter whose particles are rings (see cylinder_emitter.h), in three classes as for all emitters:
 *   CylinderEmitter         the description out of the file, with its settings
 *   RunningCylinderEmitter  made of it when its time comes in a playing effect
 *   CylinderParticle        one ring
 */
#include "game/effects/cylinder_emitter.h"

extern "C" {
extern const void *CylinderEmitter_vtable[], *Element_vtable[], *CylinderParticle_vtable[];
void CylinderParticle_construct(CylinderParticle *self, const ParticleBirth *birth);
void ElementSettings_construct(ElementSettings *);
}

/* matching device: without throw() the compiler does not test the place for 0. */
inline void *operator new(__SIZE_TYPE__, CylinderSettings *place) { return place; }

/* Registers the settings with their ranges and defaults. (One expression: see EfxDevInfo::EfxDevInfo.) */
CylinderSettings::CylinderSettings()
{
    add(this, new NewTimeColor(EffectName("PtColor2"), &secondColor)),
    add(this, new NewTimeFloat(EffectName("PtSize2"), &topRadius, 0.0f, 100.0f, 0.01f, 1.0f)),
    add(this, new NewTimeFloat(EffectName("PtHeight"), &bottomHeight, -100.0f, 100.0f, 0.1f, 0.0f)),
    add(this, new NewTimeFloat(EffectName("PtHeight2"), &topHeight, -100.0f, 100.0f, 0.1f, 0.0f)),
    add(this, new ByteParameter(EffectName("PtDiv"), &sides.value, 3, 32, 1, 6));
}

extern "C" {

static inline void construct(CylinderEmitter *self, const simd::Octaword *name)
{
    Emitter_construct_base(self, name, "CylinderEmitter");
    *(const void ***)self = CylinderEmitter_vtable;
    new (settingsOf(self)) CylinderSettings;
}

void CylinderEmitter_construct_base(CylinderEmitter *self, const simd::Octaword *name)
{
    construct(self, name);
}

/* Called while a file of an effect is read, for each <Element> of this class. */
void CylinderEmitter_construct(CylinderEmitter *self, const simd::Octaword *name)
{
    construct(self, name);
}

static inline void destruct(CylinderEmitter *self)
{
    EmitterDestructor last(self);
    *(const void ***)self = CylinderEmitter_vtable;
    settingsOf(self)->CylinderSettings::~CylinderSettings();
}

void CylinderEmitter_destruct_base(CylinderEmitter *self)
{
    destruct(self);
}

void CylinderEmitter_destruct(CylinderEmitter *self)
{
    destruct(self);
}

void CylinderEmitter_delete(CylinderEmitter *self)
{
    *(const void ***)self = CylinderEmitter_vtable;
    settingsOf(self)->CylinderSettings::~CylinderSettings();
    Emitter_destruct_base(self);
    operator delete(self);
}

/* The copy constructor of CylinderEmitter. */
struct CylinderEmitterCopy {
    u8 object[sizeof(CylinderEmitter)];

    CylinderEmitterCopy(const CylinderEmitter &from)
    {
        CylinderEmitter *self = (CylinderEmitter *)this;
        Element_constructCopy(self, &from);
        *(const void ***)self = Emitter_vtable;
        EmitterSettings_construct(&self->emission);
        Emitter_assign(self, &from);
        *(const void ***)self = CylinderEmitter_vtable;
        new (settingsOf(self)) CylinderSettings;
        if (self != &from)
            CylinderSettings_assign(settingsOf(self), settingsOf(&from));
    }
};

/* A copy with another name. No caller is known; probably it was for the effects editor. */
CylinderEmitter *CylinderEmitter_clone(const CylinderEmitter *self, const simd::Octaword &name)
{
    CylinderEmitter *copy = (CylinderEmitter *)new CylinderEmitterCopy(*self);
    if (copy)
        copy->name = name;
    return copy;
}

/* Called when the birth time of the emitter has come in a playing effect. 0 if there is no memory. */
RunningElement *CylinderEmitter_start(CylinderEmitter *self, RunningEffect *effect)
{
    void *place = effectHeap_allocate(sizeof(RunningCylinderEmitter));
    return place ? new (place) RunningCylinderEmitter(effect, self, MOST_PARTICLES) : 0;
}

/* Called for each tag inside <Element>: sets the value with this name. */
s32 CylinderEmitter_read(CylinderEmitter *self, const simd::Octaword *name, ParameterText *text)
{
    s32 state;
    if (Emitter_read(self, name, text) & EFFECT_FAILED)
        state = ParameterSet_read(settingsOf(self), name, text) ? 0 : EFFECT_FAILED;
    else
        state = 0;
    return state;
}

s32 CylinderEmitter_load(CylinderEmitter *self)
{
    /* matching device: the register and the empty asm hide that the bit is already the answer. */
    register s32 failed asm("t7") = Emitter_load(self) & EFFECT_FAILED;
    asm("" : "+r"(failed));
    return failed ? EFFECT_FAILED : 0;
}

void CylinderEmitter_releaseParameters(CylinderEmitter *self)
{
    ParameterSet_clear(settingsOf(self));
    Emitter_releaseParameters(self);
}

}

RunningCylinderEmitter::RunningCylinderEmitter(RunningEffect *effect, Emitter *emitter, s32 mostParticles)
    : RunningEmitter(effect, emitter, mostParticles)
{
}

RunningCylinderEmitter::~RunningCylinderEmitter()
{
}

/* Called by the emitter for each particle that is due. */
Particle *RunningCylinderEmitter::makeParticle(ParticleBirth *birth)
{
    Particle *place = (Particle *)effectHeap_allocate(sizeof(CylinderParticle));
    Particle *made;
    if (place) {
        CylinderParticle_construct((CylinderParticle *)place, birth);
        made = place;
    } else {
        made = 0;
    }
    return made;
}

/* The constructor of CylinderParticle: cylinder_emitter/CylinderParticle_construct.cpp */

CylinderParticle::~CylinderParticle()
{
}

/* CylinderParticle::draw: cylinder_emitter/CylinderParticle_draw.cpp */

/* The inline functions. */
extern "C" {

/* The name, the times and the class of an element; the parameters are not copied. */
void Element_constructCopy(Element *self, const Element *from)
{
    *(const void ***)self = Element_vtable;
    new (NamePlace(&self->name)) simd::Octaword(Octaword_fromText(""));
    ElementSettings_construct(&self->settings);
    if (self != from) {
        self->name = from->name;
        self->className = from->className;
        self->hidden = from->hidden;
        /* matching device: the empty asm statements and the registers keep the original order: the settings are read after
         * everything above is written, and the three unused bytes behind the switch are copied before the values. */
        asm("" : : "m"(self->hidden) : "memory");
        f32 birthTime = from->settings.birthTime, life = from->settings.life;
        u8 mask = from->settings.mask.on;
        asm("" : : "f"(birthTime), "f"(life), "r"(mask) : "memory");
        register s32 second asm("t2") = ((const s8 *)&from->settings.mask)[2];
        register s32 third asm("t3") = ((const s8 *)&from->settings.mask)[3];
        register s32 first asm("t1") = ((const s8 *)&from->settings.mask)[1];
        ((s8 *)&self->settings.mask)[1] = first;
        ((s8 *)&self->settings.mask)[2] = second;
        ((s8 *)&self->settings.mask)[3] = third;
        self->settings.birthTime = birthTime;
        self->settings.life = life;
        asm("sb %1,%0" : "=m"(self->settings.mask.on)
            : "r"(mask), "m"(self->settings.birthTime), "m"(self->settings.life));
    }
}

/* All values, but not the parameters. */
CylinderSettings *CylinderSettings_assign(CylinderSettings *self, const CylinderSettings *from)
{
    self->secondColor = from->secondColor;
    self->topRadius = from->topRadius;
    self->bottomHeight = from->bottomHeight;
    self->topHeight = from->topHeight;
    self->sides = from->sides;
    return self;
}

}
