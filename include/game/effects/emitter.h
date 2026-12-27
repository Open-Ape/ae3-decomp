#ifndef GAME_EFFECTS_EMITTER_H
#define GAME_EFFECTS_EMITTER_H

/*
 * How effects play. From the outside: effects_playAt and its sisters start an effect by the name of its description and return
 * an EffectHandle; with the handle the owner moves the effect, lets it end, or removes it.
 *
 * Inside, there are two of each thing: a description, which is never changed after loading, and what runs.
 *
 *   EffObject (effect_data.h)      RunningEffect: one of up to 128 effects that play, in the slots of RunningEffects
 *   Element, below it Emitter      RunningEmitter: one source of particles that is at work in a RunningEffect
 *   EmitterSettings                Particle: what the source makes
 *
 * The values of the settings change with time. When something starts, its random numbers are drawn from the limits of the
 * settings (TimeFloat, TimeVector) and kept as a course: the start, the change until the end, and the curve between the two.
 *
 * Emitter and RunningEmitter are the bases of the three real kinds: sprite_emitter.cpp, polyline_emitter.cpp and
 * cylinder_emitter.cpp.
 */

#include "game/effects/effect_data.h"
#include "game/effects/texture.h"

/* ---- Values that change with time ---- */

extern "C" {
/* start + change * curve(time); time runs from 0 to 1. */
f32 EffectCurve_evaluate(const EffectCurve *curve, f32 time, f32 start, f32 change);
/* The w of a vector. */
f32 Vector_getW(u128 v);
}

/* The same in place. one is always 1. (matching device: where the caller has it in a register already.) */
static inline f32 evaluate(const EffectCurve *curve, f32 time, f32 start, f32 change, const f32 &one = 1.0f)
{
    if (curve->reverseTime.on)
        time = one - time;
    f32 result = curve->function(time);
    f32 way;
    if (curve->reverseValue.on)
        way = one - result;
    else
        way = result;
    return start + change * way;
}

/* A number that was drawn: how it goes from its start to its end. */
struct FloatCourse {
    f32 start;                  /* 0x00 */
    f32 change;                 /* 0x04: until the end */
    const EffectCurve *curve;   /* 0x08 */
};

/* A number that is drawn anew each time it is needed, between a lower and an upper course. */
struct RangeCourse {
    f32 lowStart, highStart;    /* 0x00 */
    f32 lowChange, highChange;  /* 0x08 */
    const EffectCurve *curve;   /* 0x10 */
};

/* A vector or a color that was drawn. */
struct VectorCourse {
    simd::Vector start;         /* 0x00 */
    simd::Vector change;        /* 0x10 */
    const EffectCurves *curves; /* 0x20 */

    VectorCourse() {}
    VectorCourse(u128 start, u128 change, const EffectCurves *curves);
};

/* ---- The description of an emitter ---- */

/* Where the emitter stands in the effect, how it is turned and how large it is, during its life. Registered
 * by TransformSettings_register (transform_editor.cpp). */
struct TransformSettings {
    TimeVector position;        /* 0x00: "Pos" */
    TimeVector angle;           /* 0x60: "Rot": in full turns about x, y and z */
    TimeVector scale;           /* 0xC0: "Scale" */
};

/*
 * What all three kinds of emitters have in common. Times are in seconds. The remarks say when a value is drawn and what its
 * curve runs over:
 *   emitter: drawn when the emitter starts, runs over the life of the emitter
 *   birth: drawn for each birth, from limits that change over the life of the emitter
 *   particle: drawn for each particle, runs over the life of the particle
 */
struct EmitterSettings : ParameterSet {
    simd::Octaword textureName; /* 0x10: "TexName": an empty name for no texture */
    TransformSettings transform;/* 0x30: emitter */
    TimeVector gravity;         /* 0x150: "Gravity": particle: how far it is pulled away from its straight path */
    TimeVector color;           /* 0x1B0: "PtColor1": particle */
    TimeFloat particleLife;     /* 0x210: "PtLife": birth: seconds */
    TimeFloat birthRate;        /* 0x228: "BirthRate": birth: how many particles at a time */
    TimeFloat birthInterval;    /* 0x240: "BirthItvl": birth: seconds until the next particles */
    TimeFloat angle;            /* 0x258: "Angle": birth: how far they fly off the y axis: 0 along it, 0.5 across, 1 back */
    TimeFloat worldShare;       /* 0x270: "PtPosW": particle: 1: it stays in the world where it was born, 0: it moves along with
                                 * the emitter, between: partly */
    TimeFloat distance;         /* 0x288: "PtDist": particle: how far it is from the place of its birth */
    TimeFloat size;             /* 0x2A0: "PtSize": particle */
    TimeFloat distanceScale;    /* 0x2B8: "PtDistScl": factor for the distance; for the whole emitter, over its life */
    TimeFloat sizeScale;        /* 0x2D0: "PtSizeScl": the same for the size */
    TimeFloat rotationZ;        /* 0x2E8: "PtRotZ": particle: in full turns */
    TimeFloat uvSpeed;          /* 0x300: "UvSpeed": birth: how often a particle shows all pictures of its texture in its life */
    u8 textureColumns;             /* 0x318: "TexDivU": pictures of the animation side by side in the texture */
    u8 textureRows;               /* 0x319: "TexDivV" */
    u8 randomPicture;           /* 0x31A: "UvRndIdx": it begins with any of the pictures */
    u8 blendType;               /* 0x31B: "BlendType": BlendType (texture.h) */
    u8 rotateGravity;           /* 0x31C: "RotGravity": gravity turns with the emitter */
    u8 unknown_31D[3];
    f32 lodInfluence;           /* 0x320: "LodInfl": how early a distant effect gets fewer particles; 0: never */
    EffectTexture *texture;     /* 0x324: or 0 */

    EmitterSettings();
    virtual ~EmitterSettings();
};

struct Emitter : Element {
    EmitterSettings emission;   /* 0x50 */

    Emitter(const simd::Octaword &name, const char *className);
    virtual ~Emitter();
    virtual s32 read(const simd::Octaword *name, ParameterText *text);
    virtual s32 load();
    virtual void releaseParameters();
};

/* sizeof is 0x380. The three classes below begin with their own settings at 0x380: another ParameterSet. */

/* Particles that are single pictures (sprite_emitter.cpp). */
struct SpriteEmitter : Emitter {
    u8 unknown_380[0x390 - 0x380];

    SpriteEmitter(const simd::Octaword &name);
    virtual ~SpriteEmitter();
    virtual Element *clone();
    virtual RunningElement *start(RunningEffect *effect);
};

/* Particles that draw a line of the points where they have been (polyline_emitter.cpp). */
struct PolylineEmitter : Emitter {
    u8 unknown_380[0x400 - 0x380];

    PolylineEmitter(const simd::Octaword &name);
    virtual ~PolylineEmitter();
    virtual Element *clone();
    virtual RunningElement *start(RunningEffect *effect);
};

/* Particles in the shape of a cylinder (cylinder_emitter.cpp). */
struct CylinderEmitter : Emitter {
    u8 unknown_380[0x440 - 0x380];

    CylinderEmitter(const simd::Octaword &name);
    virtual ~CylinderEmitter();
    virtual Element *clone();
    virtual RunningElement *start(RunningEffect *effect);
};

extern "C" {
/* Finds the texture by its name; EFFECT_FAILED if there is none. The texture's own columns and rows replace the settings. */
s32 EmitterSettings_loadTexture(EmitterSettings *self);
void EmitterSettings_releaseTexture(EmitterSettings *self);
/* Copies the settings of another emitter and gets the texture for itself. */
Emitter *Emitter_assign(Emitter *self, const Emitter *other);
}

/* ---- What runs ---- */

/* The axes and the position with the size in them, for calculating, and the size once more by itself. */
struct EffectFrame {
    Matrix matrix;              /* 0x00 */
    simd::Vector scale;         /* 0x40 */
};

/* The frame of a whole effect in the world. */
struct EffectWorldFrame : EffectFrame {
    f32 largestScale;           /* 0x50: the largest of the three sizes */
    f32 depthShift;             /* 0x54: particles are drawn nearer to the camera by this many of their sizes; 1 at first */
};

/* TransformSettings as drawn for one emitter, and its placement in the effect at the present time (transform_editor.cpp). */
struct ElementTransform {
    VectorCourse position;      /* 0x00 */
    VectorCourse angle;         /* 0x30 */
    VectorCourse scale;         /* 0x60 */
    EffectPlacement placement;  /* 0x90 */
};

extern "C" {
/* Makes the parameters "Pos", "Rot" and "Scale" of the settings and adds them to the set. */
void TransformSettings_register(TransformSettings *self, ParameterSet *parameters);
/* Draws the random numbers for one emitter. */
void ElementTransform_construct(ElementTransform *self, const TransformSettings *settings);
/* Sets the placement for this time: 0 is the start of the emitter, 1 its end. */
void ElementTransform_update(ElementTransform *self, f32 time);
}

struct RunningEmitter;

/* All that a new particle needs to know. There is only one of these; it is filled again for each particle. */
struct ParticleBirth {
    const Emitter *element;     /* 0x00 */
    RunningEmitter *emitter;    /* 0x04 */
    EffectFrame frame;          /* 0x10: of the emitter in the world */
    simd::Vector origin;        /* 0x60: where it is born, in the world */
    simd::Vector localDirection;/* 0x70: where it flies, seen from the emitter */
    simd::Vector direction;     /* 0x80: the same in the world */
    f32 life;                   /* 0x90: seconds */
    f32 uvSpeed;                /* 0x94 */
    f32 distanceScale;          /* 0x98 */
    f32 sizeScale;              /* 0x9C */
    f32 effectTime;             /* 0xA0: time and age of the RunningEffect */
    f32 effectAge;              /* 0xA4 */
};

/* What drawing a particle needs to know of its emitter. */
struct ParticleView {
    const EffectWorldFrame *effect; /* 0x00 */
    const Emitter *element;     /* 0x04 */
    RunningEmitter *emitter;    /* 0x08 */
    f32 meanScale;              /* 0x0C: of the effect */
    EffectFrame frame;          /* 0x10: of the emitter in the world */
};

/* A particle; the common part of the three kinds is BaseParticle (particle.h). */
struct Particle {
    virtual ~Particle();
    virtual void step(const Emitter *element, f32 seconds) = 0;
    virtual void draw(const ParticleView *view, f32 time) = 0;
};

/* The particles of one emitter. It takes only a certain number. */
struct ParticleList : List<Particle *> {
    s32 capacity;               /* 0x04 */
    s32 count;                  /* 0x08 */
};

/* An emitter at work. */
struct RunningEmitter : RunningElement {
    ParticleList *particles;    /* 0x14 */
    f32 due;                    /* 0x18: particles that are still to be made; the fraction is kept for the next time */
    f32 nextBirth;              /* 0x1C: at this time of the emitter */
    RangeCourse particleLife;   /* 0x20 */
    RangeCourse birthRate;      /* 0x34 */
    RangeCourse birthInterval;  /* 0x48 */
    RangeCourse angle;          /* 0x5C */
    RangeCourse uvSpeed;        /* 0x70 */
    FloatCourse distanceScale;  /* 0x84 */
    FloatCourse sizeScale;      /* 0x90 */
    ElementTransform transform; /* 0xA0 */

    /* capacity: how many particles it can have at a time */
    RunningEmitter(RunningEffect *effect, Emitter *element, s32 capacity);
    virtual ~RunningEmitter();
    virtual s32 step(f32 seconds);
    virtual void draw(const EffectWorldFrame *effectFrame, f32 seconds);
    /* Makes a particle of the right kind; 0 if there is no memory. */
    virtual Particle *makeParticle(ParticleBirth *birth);
};

/* sizeof is 0x180. */

extern "C" {
/* The frame of the emitter in the world, from that of its effect. */
void RunningEmitter_getFrame(RunningEmitter *self, const EffectFrame *effectFrame, EffectFrame *out);
}

/* What RunningEffect::Playback::state says. */
enum RunningEffectState {
    EFFECT_STOPPED = 0,         /* stands still */
    EFFECT_PLAYING = 1,
    EFFECT_ENDED = 2            /* its slot becomes free in this field */
};

/* How an effect is told to end. */
enum EffectStop {
    STOP_NOTHING = 0,
    STOP_SOON = 1,              /* this is its last round, and it takes at most one more second */
    STOP_NEVER = 2,             /* the opposite: it goes on for ever */
    STOP_NOW = 3                /* it disappears */
};

/* Which camera an effect is drawn with (RunningEffect::layer). */
enum EffectLayer {
    EFFECT_IN_WORLD = 0,        /* the camera of the scene */
    EFFECT_ON_SCREEN = 1        /* a fixed one at (0, 0, 0) that looks along z: for effects over the whole picture */
};

extern "C" void *effectHeap_allocate(u32 size);

/* The elements of an effect that are at work. */
typedef List<RunningElement *> RunningElementList;

/* An effect that plays. RunningEffects_play makes it from a description. */
struct RunningEffect {
    EffectPlacement placement;  /* 0x00: where its owner wants it; may be changed at any time */
    EffectWorldFrame world;     /* 0x50: the same with the size that the description adds */
    struct Playback {
        u8 state;               /* 0xB0: RunningEffectState */
        u8 movesInPause;        /* 0xB1: moves although effects_paused is set */
        u16 roundsLeft;         /* 0xB2: 1 is the last round, 0: without an end */
        s32 delay;              /* 0xB4: fields until it begins */
        f32 speed;              /* 0xB8: 1 is normal */
        f32 totalTime;          /* 0xBC: seconds of a round */
        f32 time;               /* 0xC0: seconds of this round that are over */
        f32 age;                /* 0xC4: seconds since the start */
    } playback;
    /* What it moves along with. Each of the four pointers may be 0. */
    struct Following {
        s32 fields;             /* 0xC8: for how many fields it follows; -1: always, 0: not at all */
        s32 atEnd;              /* 0xCC: EffectStop: what happens when the fields are over */
        const simd::Vector *position;   /* 0xD0 */
        const simd::Vector *direction;  /* 0xD4: for the y axis */
        const simd::Vector *scale;      /* 0xD8 */
        const Matrix *matrix;           /* 0xDC: in place of the other three */
    } following;
    VectorCourse scale;         /* 0xE0: this round's EfxCommon::scale */
    FloatCourse tracker;        /* 0x110: this round's EfxCommon::tracker */
    EffObject *description;     /* 0x11C */
    RunningElementList *elements;   /* 0x120: those at work */
    u8 *started;                /* 0x124: for each element of the description: 1 if it has begun in this round */
    s32 layer;                  /* 0x128: EffectLayer */
    f32 screenShare;            /* 0x12C: how much of the screen it covers */
    f32 lod;                    /* 0x130: 1, or less if it covers less of the screen than EfxCommon::lodThreshold */
    s32 steps;                  /* 0x134: how often it was moved */
    f32 timeLimit;              /* 0x138: it ends when time gets here; negative: no limit */
    bool outOfView;             /* 0x13C: is not drawn */
    bool alwaysInView;          /* 0x13D: only its size on the screen is tested, not whether it is in the picture */

    RunningEffect(EffObject *description, const EffectPlacement &placement);
    ~RunningEffect();
    /* Its memory comes from the heap for effects. */
    static void *operator new(__SIZE_TYPE__ size) { return effectHeap_allocate(size); }
    static void operator delete(void *memory) { effectHeap_release(memory); }
};

/* sizeof is 0x140. */

/* A place for an effect that plays. The serial number changes with each effect, so an old handle does not reach a new one. */
struct EffectSlot {
    RunningEffect *effect;      /* 0 if the slot is free */
    u16 serial;

    EffectSlot() : effect(0), serial(0) {}
    EffectSlot(RunningEffect *filling, s32 number) : effect(filling), serial(number) {}
    ~EffectSlot() {}
};

enum { EFFECT_SLOTS = 128 };    /* as the number of a slot: no slot */

/* All effects that play. */
struct RunningEffects {
    struct Slots {
        EffectSlot *slots;      /* EFFECT_SLOTS of them */

        Slots();
        ~Slots() { delete[] slots; }
    } *contents;

    RunningEffects();
    ~RunningEffects();
};

/* What the rest of the game holds of an effect that it has started. */
struct EffectHandle {
    u16 slot;                   /* 0xFFFF: none */
    u16 serial;
};

extern "C" {
/* An effect without elements. Whoever asks for the data of an effect that is gone gets this one and may write to it. */
extern RunningEffect *effects_dummy;

RunningEffect *RunningEffects_getDummy(RunningEffects *self);
/* Starts the effect with this name and returns the number of its slot; EFFECT_SLOTS if the name is unknown, all slots are in
 * use or less than 0x4000 bytes of the main memory are left. */
u16 RunningEffects_play(RunningEffects *self, const simd::Octaword *name, const EffectPlacement *placement);
s32 RunningEffects_isAlive(RunningEffects *self, u16 slot, u16 serial);
/* The effect in this slot or 0; effects_dummy for the number EFFECT_SLOTS and above. */
RunningEffect *RunningEffects_get(RunningEffects *self, u16 slot);
u16 RunningEffects_serialOf(RunningEffects *self, s32 slot);
/* Deletes the effect at once; EFFECT_FAILED if there is none. */
s32 RunningEffects_remove(RunningEffects *self, u16 slot);
/* how: EffectStop */
s32 RunningEffects_stop(RunningEffects *self, s32 slot, s32 how);
/* Deletes the effects whose descriptions belong to this EffectGroup, or all. */
void RunningEffects_removeGroup(RunningEffects *self, s32 group);
/* In each field: all effects move; before drawing they follow what they are tied to; then they are drawn, layer by layer. */
void RunningEffects_update(RunningEffects *self);
void RunningEffects_follow(RunningEffects *self);
void RunningEffects_draw(RunningEffects *self, s32 layer);

/* --- for the rest of the game --- */

/* Start an effect. The scale has a factor for each of x, y and z. The y axis of the effect goes along the direction, which has
 * the length 1; without a direction it goes straight up. */
EffectHandle *effects_playAlong(EffectHandle *out, const simd::Octaword *name, u128 position, u128 scale, u128 direction);
EffectHandle *effects_playScaled(EffectHandle *out, const simd::Octaword *name, u128 position, u128 scale);
EffectHandle *effects_playAt(EffectHandle *out, const simd::Octaword *name, u128 position);
EffectHandle *effects_playWithMatrix(EffectHandle *out, const simd::Octaword *name, const Matrix *matrix);

/* 1 as long as the effect plays. */
s32 EffectHandle_isAlive(const EffectHandle *self);
/* Forgets the effect without a change to it. */
void EffectHandle_clear(EffectHandle *self);
/* Deletes the effect at once. */
void EffectHandle_remove(EffectHandle *self);
/* Lets the effect end and forgets it. how: EffectStop, mostly STOP_SOON. */
void EffectHandle_stop(EffectHandle *self, s32 how);
/* Parts of the effect that may be read and changed; those of effects_dummy if the effect is gone. */
EffectPlacement *EffectHandle_placement(const EffectHandle *self);
RunningEffect::Playback *EffectHandle_playback(const EffectHandle *self);
RunningEffect::Following *EffectHandle_following(const EffectHandle *self);
void EffectHandle_setLayer(const EffectHandle *self, s32 layer, f32 unused);
void EffectHandle_setAlwaysInView(const EffectHandle *self);
void EffectHandle_setDepthShift(const EffectHandle *self, f32 sizes);

/* effects_start and effects_stop for the rest of the game; true if it worked. */
s32 effects_initialize(EffectHost *host);
void effects_terminate();
void effects_removeAll();
void effects_setHidden(s32 hidden);
void effects_setEnabled(s32 enabled);
void effects_setPaused(s32 paused);
u8 effects_arePaused();

/* The heap for effects that play, their emitters and their particles. create gives 0 if there is one already. */
struct EffectBlock *effectHeap_create(s32 size);
void effectHeap_destroy();
s32 effectHeap_bytesLeft();
void *effectHeap_allocate(u32 size);
void effectHeap_release(void *memory);
}

#endif
