#ifndef GAME_EFFECTS_PARTICLE_H
#define GAME_EFFECTS_PARTICLE_H

/*
 * The common part of all particles: their values and how they are drawn from the settings. emitter.h describes who makes, moves
 * and draws them; the three kinds are in cylinder_emitter.h, polyline_emitter.h and sprite_emitter.h.
 *
 * A particle is made from a ParticleBirth. At that moment all its random values are drawn: for each setting where the value
 * starts and how much it changes during its life (FloatCourse, VectorCourse). After that only its age counts.
 */

#include "game/effects/emitter.h"
#include "game/effects/graphics.h"
#include "effect_random.h"

extern "C" {
/* One lane of a vector: x, y, z; and a vector from four numbers. */
f32 simd_getX(u128 v);
f32 simd_getY(u128 v);
f32 simd_getZ(u128 v);
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
/* matching device: the same function, whose answer is stored without a copy to another register. */
VecWords colorFrom(f32 x, f32 y, f32 z, f32 w) asm("simd_Vector_make");
}

/* A point moved by a matrix; the result takes the place of the point. (See transform in geometry.h.) */
static inline Vec moved(const Matrix &m, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, (Vec)m.row[0].quad, v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.row[1].quad, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.row[2].quad, v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.row[3].quad, v, 8, v);
}
static inline Vec asVec(u128 v) { return (Vec)v; }

/* The lanes of a vector by way of an integer. */
static inline f32 laneBits(u128 v)
{
    s32 bits;
    /* matching device: the low word as an integer, which then becomes a float without a conversion. */
    asm("sll %0,%1,0" : "=r"(bits) : "r"(v));
    union { s32 bits; f32 value; } word;
    word.bits = bits;
    return word.value;
}
static inline f32 laneY(u128 v) { return laneBits((u128)__builtin_mips5900_prot3w((VecWords)v)); }
static inline u128 upperHalf(u128 v) { return (u128)__builtin_mips5900_pcpyud((VecPairs)v, (VecPairs)(u128)0); }
static inline f32 laneZ(u128 v) { return laneBits(upperHalf(v)); }
static inline f32 laneW(u128 v) { return laneBits((u128)__builtin_mips5900_prot3w((VecWords)upperHalf(v))); }

/* FloatCourse of a particle, with a function for its value at a time from 0 to 1. */
struct ParticleFloat {
    f32 start;                  /* 0x00 */
    f32 change;                 /* 0x04: until the end */
    const EffectCurve *curve;   /* 0x08 */

    f32 at(f32 time) { return evaluate(curve, time, start, change); }
};

/* The same for VectorCourse, used for colors. The original has two forms; the second also calls functions for the lanes of the
 * start. */
struct ParticleColor {
    simd::Vector start;         /* 0x00 */
    simd::Vector change;        /* 0x10 */
    const EffectCurve *curves;  /* 0x20: red, green, blue, alpha */

    u128 at(f32 time)
    {
        f32 red = evaluate(&curves[0], time, getX(start.quad), simd_getX(change.quad));
        f32 greenChange = simd_getY(change.quad);
        f32 green = EffectCurve_evaluate(&curves[1], time, laneY(start.quad), greenChange);
        f32 blueChange = simd_getZ(change.quad);
        f32 blue = EffectCurve_evaluate(&curves[2], time, laneZ(start.quad), blueChange);
        f32 alphaChange = Vector_getW(change.quad);
        f32 alpha = EffectCurve_evaluate(&curves[3], time, laneW(start.quad), alphaChange);
        return simd_Vector_make(red, green, blue, alpha);
    }
    VecWords atByCalls(f32 time)
    {
        f32 red = evaluate(&curves[0], time, getX(start.quad), simd_getX(change.quad));
        f32 greenChange = simd_getY(change.quad);
        f32 green = EffectCurve_evaluate(&curves[1], time, simd_getY(start.quad), greenChange);
        f32 blueChange = simd_getZ(change.quad);
        f32 blue = EffectCurve_evaluate(&curves[2], time, simd_getZ(start.quad), blueChange);
        f32 alphaChange = Vector_getW(change.quad);
        f32 alpha = EffectCurve_evaluate(&curves[3], time, Vector_getW(start.quad), alphaChange);
        return colorFrom(red, green, blue, alpha);
    }
};

/* The object behind Particle, of which emitter.h only shows the virtual functions. */
struct BaseParticle {
    f32 life;                   /* 0x04: seconds; 0: is not drawn */
    f32 bornAtAge;              /* 0x08: age and time of the RunningEffect at the birth */
    f32 bornAtTime;             /* 0x0C */
    f32 time;                   /* 0x10: seconds since the birth */
    f32 sizeScale;              /* 0x14: "PtSizeScl": for all its sizes */
    f32 uvSpeed;                /* 0x18: "UvSpeed": how often the animation runs during the life */
    s32 firstPicture;           /* 0x1C: of the animation */
    EffectFrame birthFrame;     /* 0x20: of the emitter at the birth, for a particle that stays where it was born */
    simd::Vector origin;        /* 0x70: where it was born, in the world */
    simd::Vector localDirection;/* 0x80: where it flies, seen from the emitter, times "PtDistScl" */
    simd::Vector direction;     /* 0x90: the same in the world */
    f32 picture[4];             /* 0xA0: the part of the texture: left, top, right, bottom (BaseParticle_updatePicture) */
    VectorCourse gravity;       /* 0xB0: "Gravity" */
    ParticleFloat distance;     /* 0xE0: "PtDist" */
    ParticleFloat size;         /* 0xEC: "PtSize" */
    ParticleFloat worldShare;   /* 0xF8: "PtPosW" */
    ParticleFloat rotation;     /* 0x104: "PtRotZ" */
    ParticleColor color;        /* 0x110: "PtColor1" */

    BaseParticle() {}           /* does nothing, for the classes below: they call BaseParticle_construct */
    /* The real constructor (particle.cpp): takes over the birth and draws all random values. */
    BaseParticle(const ParticleBirth *birth);
    virtual ~BaseParticle() {}
    virtual void step(const Emitter *element, f32 seconds) = 0;
    /* time: its age as a part of its life, 0 to 1. */
    virtual void draw(const ParticleView *view, f32 time) = 0;

    static void *operator new(__SIZE_TYPE__, void *place) { return place; }
    static void operator delete(void *memory) { effectHeap_release(memory); }
};

/* sizeof is 0x140. */

extern "C" {
/* BaseParticle::BaseParticle(birth), for the constructors of the three kinds. */
void BaseParticle_construct(BaseParticle *self, const ParticleBirth *birth);
/* Where the particle is: as a point, and as a matrix with the axes of what it moves along with. */
u128 BaseParticle_positionAt(const BaseParticle *self, const ParticleView *view, f32 time);
void BaseParticle_getFrame(const BaseParticle *self, const ParticleView *view, Matrix *out, f32 time);
/* "PtRotZ" as a matrix: around the z axis for particles that face the camera, around the y axis for the others. */
void BaseParticle_getTurnZ(const BaseParticle *self, Matrix *out, f32 time);
void BaseParticle_getTurnY(const BaseParticle *self, Matrix *out, f32 time);
}

/* ---- Drawing the random numbers of a course ---- */

extern "C" ParticleColor VectorCourse_construct(s128 start, s128 change, const EffectCurve *curves);

/* Fills a ParticleFloat from a TimeFloat: the start lies between min and max, the end between dmin and dmax. The end may be given
 * as an offset to the start.
 * matching device: a macro, so that every number is addressed from the object that holds the setting. */
#define PICK_COURSE(course, setting)                                                                                \
    {                                                                                                               \
        ParticleFloat *target = &(course);                                                                          \
        const EffectCurve *curve = &(setting).curve;                                                                \
        f32 start = (setting).limits[0] + ((setting).limits[1] - (setting).limits[0]) * randomUnit();               \
        f32 end = (setting).limits[2] + ((setting).limits[3] - (setting).limits[2]) * randomUnit();                 \
        f32 change;                                                                                                 \
        if ((setting).curve.offset.on)                                                                              \
            change = end;                                                                                           \
        else                                                                                                        \
            change = end - start;                                                                                   \
        ParticleFloat picked;                                                                                       \
        picked.start = start;                                                                                       \
        picked.change = change;                                                                                     \
        picked.curve = curve;                                                                                       \
        *target = picked;                                                                                           \
    }

/* The same for the setting "PtColor2" of a CylinderEmitter or a PolylineEmitter. The original has two versions of it, which make
 * the vector (1, 1, 1, 1) in place or by a call. */
template <class EmitterKind>
static inline ParticleColor pickSecondColor(const EmitterKind *parts, bool onesInPlace) __attribute__((always_inline));
template <class EmitterKind> static inline ParticleColor pickSecondColor(const EmitterKind *parts, bool onesInPlace)
{
#define SETTING parts->own.secondColor
#define LIMIT(row) ((const s128 *)SETTING.limits)[row]
    const EffectCurve *curves = SETTING.curves.lane;
    Vec range, endRange, others, subtracted, change;
    s128 start = LIMIT(0);
    range = __builtin_mips5900_vsub(15, (Vec)LIMIT(1), (Vec)start, range);
    range = __builtin_mips5900_vmul(15, range, randomVector(), range);
    s128 end = LIMIT(2);
    endRange = __builtin_mips5900_vsub(15, (Vec)LIMIT(3), (Vec)end, endRange);
    start = (s128)__builtin_mips5900_vadd(15, (Vec)start, range, range);
    endRange = __builtin_mips5900_vmul(15, endRange, randomVector(), endRange);
    end = (s128)__builtin_mips5900_vadd(15, (Vec)end, endRange, endRange);

    s128 ones;
    if (!onesInPlace)
        ones = (s128)simd_Vector_make(1.0f, 1.0f, 1.0f, 1.0f);
    /* 1 in each lane whose end is an offset to the start. */
    s32 x = SETTING.curves.lane[0].offset.on != 0;
    s32 y = SETTING.curves.lane[1].offset.on != 0;
    s32 z = SETTING.curves.lane[2].offset.on != 0;
    s32 w = SETTING.curves.lane[3].offset.on != 0;
    if (onesInPlace)
        ones = (s128)makeVecHighFirst(1.0f, 1.0f, 1.0f, 1.0f);
    Vec offsets = (Vec)simd_Vector_make(x, y, z, w);

    /* The start is subtracted from the end in the other lanes. */
    others = __builtin_mips5900_vsub(15, (Vec)ones, offsets, others);
    subtracted = __builtin_mips5900_vmul(15, (Vec)start, others, subtracted);
    change = __builtin_mips5900_vsub(15, (Vec)end, subtracted, change);
    return VectorCourse_construct(start, (s128)change, curves);
#undef SETTING
#undef LIMIT
}

/* An emitter with its own settings, which lie behind those of Emitter. (emitter.h leaves this place open.) */
template <class Settings> struct EmitterParts {
    u8 emitter[sizeof(Emitter)];
    Settings own;               /* 0x380 */
};

/* How many particles one emitter may have at the same time. */
enum { MOST_PARTICLES = 255 };

/* What the three classes below Emitter need from it. */
extern "C" {
extern const void *Emitter_vtable[];
void Emitter_construct_base(Emitter *self, const simd::Octaword *name, const char *className);
void Emitter_destruct_base(Emitter *self);
void EmitterSettings_construct(EmitterSettings *self) asm("_ZN15EmitterSettingsC1Ev");
s32 Emitter_read(Emitter *self, const simd::Octaword *name, ParameterText *text);
s32 Emitter_load(Emitter *self);
void Emitter_releaseParameters(Emitter *self);
/* The copy constructor of Element. The copy has no parameters, so it cannot read settings any more. */
void Element_constructCopy(Element *self, const Element *from);
}

/* TimeFloatParameter and TimeColorParameter (parameter.h) for the settings of the three classes. Their constructors are
 * called, not repeated in place. */
extern "C" {
void TimeFloatParameter_construct(void *, const simd::Octaword &name, TimeFloat *value, f32 min, f32 max, f32 step,
                                  f32 standard);
void TimeColorParameter_construct(void *, const simd::Octaword &name, TimeVector *value)
    asm("_ZN18TimeColorParameterC1ERKN4simd8OctawordEP10TimeVector");
}
struct NewTimeFloat {
    u8 object[sizeof(TimeFloatParameter)];

    NewTimeFloat(const simd::Octaword &name, TimeFloat *value, f32 min, f32 max, f32 step, f32 standard)
    {
        TimeFloatParameter_construct(this, name, value, min, max, step, standard);
    }
};
struct NewTimeColor {
    u8 object[sizeof(TimeColorParameter)];

    NewTimeColor(const simd::Octaword &name, TimeVector *value) { TimeColorParameter_construct(this, name, value); }
};

/* Appends one of these or a ByteParameter to the settings. */
static inline void add(ParameterSet *settings, NewTimeFloat *added) { ParameterSet_add(settings, (Parameter *)added); }
static inline void add(ParameterSet *settings, NewTimeColor *added) { ParameterSet_add(settings, (Parameter *)added); }
static inline void add(ParameterSet *settings, Parameter *parameter) { ParameterSet_add(settings, parameter); }

/* A byte with three unused ones behind it, which are copied too. */
struct PaddedByte {
    struct Filling {
        s8 bytes[3];
    };
    u8 value;
    Filling filling;

    PaddedByte() {}
    PaddedByte &operator=(const PaddedByte &from)
    {
        filling = from.filling;
        value = from.value;
        return *this;
    }
};

/* Destroys the Emitter in one of the three classes as the last step of their destructors. */
struct EmitterDestructor {
    Emitter *emitter;
    EmitterDestructor(Emitter *of) : emitter(of) {}
    ~EmitterDestructor() { Emitter_destruct_base(emitter); }
};

#endif
